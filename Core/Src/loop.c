#include "loop.h"
#include "telemetry_packet.h"
  uint8_t rx_buffer[4];      // Буфер приёма
  uint8_t rx_temp;            // Временный байт
  uint8_t rx_index = 0;       // Индекс в буфере
  uint8_t command_ready = 0;  // Флаг готовности команды
  uint8_t process_command(void);
  extern UART_HandleTypeDef huart1;
  extern UART_HandleTypeDef huart3;
  extern volatile uint8_t EXTI_0;
  enum Cmd{
	  UP,
	  WD,

  };
  static TelemetryPacket rx_packet;

	void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
		{

		    if (huart->Instance == USART3)
		    {
		    	HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);  // пРОВЕРКА НА ВХОЖДЕНИЕ В ПЕРЫВАНИЕ(переключение светодиода)
		        /* Проверка на конец строки (символы \r или \n) */
		        if (rx_temp == 0x0D || rx_temp == 0x0A)
		        {
		            if (rx_index > 0)
		            {
		                rx_buffer[rx_index] = '\0';  // Завершаем строку
		                command_ready = 1;           // Сигналим, что команда готова
		            }
		            rx_index = 0;  // Сброс индекса для следующей команды
		        }
		        else if (rx_index < sizeof(rx_buffer) - 1)
		        {
		            rx_buffer[rx_index++] = rx_temp;  // Сохраняем символ
		        }
		        else
		        {
		            rx_index = 0;  // Переполнение буфера — сброс
		        }

		        /* Возобновляем приём следующего байта */
		        HAL_UART_Receive_IT(&huart3, &rx_temp, 1);
		    }
		}

void loop(){
	LL_SPI_Enable(SPI1);
	//////////////////////////////////////////////////////////////////////////////////////
	//								ПРОТОТИПЫ ФУНКЦИЙ									//
	//////////////////////////////////////////////////////////////////////////////////////
	void inc_array(uint8_t array[], uint8_t size);
	//////////////////////////////////////////////////////////////////////////////////////
	//								УСЛОВНАЯ КОМПИЛЯЦИЯ									//
	//////////////////////////////////////////////////////////////////////////////////////

	uint8_t temp1;																	// Вспомогательная переменная
	uint8_t data[DATA_SIZE] = {0};													// Массив для обмена данными
	uint8_t data_in[DATA_SIZE];												// Массив приема телеметрии
	init_NRF24L01();
	HAL_UART_Receive_IT(&huart3, &rx_temp, 1);
	uint8_t consecutive_errors = 0;
	uint32_t last_success = HAL_GetTick();
/*************************************************************************************
							УСТРОЙСТВО ПЕРЕДАТЧИК
*************************************************************************************/
	tx_default_addr(0x2222222222);													// Задание адреса передачи
	rx_default_addr(0x1111111111);													// Задание адреса приема (для канала 1)

	while(1){
		if (command_ready){
			uint8_t cmd = process_command();
			uint8_t send_result;

			if (cmd == UP){
				data[0] = 1;
				send_result = send_data_NRF24(data);

				if (send_result == OK) {
					outText("t1.txt", "OK");
					consecutive_errors = 0;
					last_success = HAL_GetTick();
				} else {
					consecutive_errors++;
					outText("t1.txt", "ERR");
					// Если слишком много ошибок подряд - экстренный сброс
					if (consecutive_errors >= 3) {
						reset_spi_peripheral();
						consecutive_errors = 0;
					}
				}

			} else if (cmd == WD) {
				data[0] = 2;
				send_result = send_data_NRF24(data);

				if (send_result == OK) {
					outText("t1.txt", "OK");
					consecutive_errors = 0;
					last_success = HAL_GetTick();
				} else {
					consecutive_errors++;
					outText("t1.txt", "ERR");
					reset_spi_peripheral();
					if (consecutive_errors >= 3) {
						reset_spi_peripheral();
						consecutive_errors = 0;
					}
				  }
			}
			command_ready = 0;
		}

		if(EXTI_0 == 1){											//Если поступило сообщение на антенну NRF, то ...

		    EXTI_0 = 0;  											//ВАЖНО: СБРАСЫВАЕМ ФЛАГ!
			HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);  // пРОВЕРКА
			set_bit_reg_NRF24(STATUS, RX_DR);												// Сброс флага успешного приема пакета
			LL_GPIO_ResetOutputPin(CSN_GPIO_Port,CSN_Pin );
			SPI_Transfer(R_RX_PAYLOAD);
			for (uint8_t i=0; i<31; i++){
				data_in[i] = SPI_Transfer(NOP);
			}
			 if (data_in[0] == 0xAA) {
				 memcpy(&rx_packet, &data_in, sizeof(TelemetryPacket));
//				 HAL_UART_Transmit(&huart1, data_in, 32, 100);
			 }
			LL_GPIO_SetOutputPin(CSN_GPIO_Port,CSN_Pin );
			write_reg_NRF24(STATUS, 0x70);  // КЛЮЧЕВАЯ СТРОКА!
		}

			outNumber("t2.txt", rx_packet.roll);
			outNumber("t3.txt", rx_packet.pitch);
			outNumber("t4.txt", rx_packet.yaw);
			outNumber("t5.txt", rx_packet.throttle);

		}
}
/*************************************************************************************
								УВЕЛИЧЕНИЕ МАССИВА НА 1
*************************************************************************************/
void inc_array(uint8_t array[], uint8_t size){
	for(uint8_t i=0; i<size; i++){
		if (++array[i] !=0 ) return;
	}
}

/*************************************************************************************
								Обработка команды от Nextion
*************************************************************************************/
uint8_t process_command(void){
    /* Сравнение с командой "UP" */
    if (strcmp((char*)rx_buffer, "UP") == 0)
    {
    	outText("t0.txt", "TakeUP");
    	return UP;
    	command_ready = 0;
    }
    else if (strcmp((char*)rx_buffer, "WD") == 0)
    {
    	outText("t0.txt", "WD");
    	return WD;
    	command_ready = 0;
    }
    command_ready = 0;
    return 0;
}

