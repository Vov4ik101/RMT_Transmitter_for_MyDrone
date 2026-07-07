#include "loop.h"
#include "telemetry_packet.h"
uint8_t flag_T = 0;	//Флаг, для отслеживания успешной передачи
uint8_t flag_R = 0;	//Флаг, для отслеживания успешного приема
uint8_t rx_buffer[5];      // Буфер приёма для USART
uint8_t rx_temp;            // Временный байт (USART)
uint8_t rx_index = 0;       // Индекс в буфере (USART)
uint8_t command_ready = 0;  // Флаг готовности команды (USART)
uint8_t process_command(void); // обработка команды, принятой по USART
extern UART_HandleTypeDef huart1; //Структура для USART1
extern UART_HandleTypeDef huart3; //Структура для USART2

static uint32_t last_time = 0; //Переменная для реализации задержки в коде
const uint32_t INTERVAL_MS = 0.3;  //Переменная для реализации задержки в коде (сколько ждать)

extern volatile uint8_t EXTI_0; //Флаг, указывающий на то, что уровень на выводе IRQ у NRF переключился - пришел 32-байтный пакет данных
enum Cmd{
THUP, // газ вверх
THDW, // газ вниз
RPUP, // Roll P UP
RIUP, // Roll I UP
RDUP, // Roll D UP
RPDW, // Roll P DOWN
RIDW, // Roll I DOWN
RDDW, // Roll D DOWN
PPUP, // Pich P UP
PIUP, // Pich I UP
PDUP, // Pich D UP
PPDW, // Pich P DOWN
PIDW, // Pich I DOWN
PDDW, // Pich D DOWN
YPUP, // YOW P UP
YIUP, // YOW I UP
YDUP, // YOW D UP
YPDW, // YOW P DOWN
YIDW, // YOW I DOWN
YDDW  // YOW D DOWN
}; //Структура для обработки команды по UART
static TelemetryPacket1 rx_packet1; // Выделение места для копирования принятого сообщения №1
static TelemetryPacket2 rx_packet2; // Выделение места для копирования принятого сообщения №2
static TelemetryPacket3 rx_packet3; // Выделение места для копирования принятого сообщения №3
static TelemetryPacket4 rx_packet4; // Выделение места для копирования принятого сообщения №4

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart){ // Переопределение слабой функции - Что делать при приеме сообщения по USART
	if (huart->Instance == USART3) //Если получили сообщение по USART3, то
	{
//		HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);  //Переключение светодиода для визуального контроля
		if (rx_temp == 0x0D || rx_temp == 0x0A) //Проверка на конец строки (символы \r или \n)
		{
			if (rx_index > 0) // Если это конец строки и это уже не первый принятый байт, то
			{
				rx_buffer[rx_index] = '\0';  // Завершаем строку нулем
				command_ready = 1;           // Выставляем флаг готовности команды, принятой по USART
			}
			rx_index = 0;  // Сбрасываем индекс для приема следующей команды
		}
		else if (rx_index < sizeof(rx_buffer) - 1) // Иначе, если мы приняли меньше байт, чем содержит одна команда(буфер-массив rx_buffer[]), то
		{
			rx_buffer[rx_index++] = rx_temp;  // Добавляем в этот буфер принятый байт и увеличиваем индекс на 1
		}
		else // Если мы приняли больше байт, чем состовляет одна команда и до сих пор не получили байта конца строки, то
		{
			rx_index = 0;  // Переполнение буфера — сбрасываем индекс и начинаем принимать следующий байт
		}
		HAL_UART_Receive_IT(&huart3, &rx_temp, 1);//Возобновляем приём следующего байта
	}
}

void loop(){
uint8_t temp1; // Вспомогательная переменная
uint8_t data[DATA_SIZE] = {0}; // Массив для отправки данных по SPI
uint8_t data_in[DATA_SIZE] = {0}; // Массив для приема данных по SPI
LL_SPI_Enable(SPI1); //Включаем передачу по SPI
init_NRF24L01(); // Процедура инициализации NRF
tx_default_addr(0x2222222222); // Задание адреса передачи
rx_default_addr(0x1111111111); // Задание адреса приема

HAL_UART_Receive_IT(&huart3, &rx_temp, 1); //Получаем один байт по USART в неблокирующем мк-контроллер режиме

	while(1){
		uint32_t now = HAL_GetTick();
		if (command_ready){
			uint8_t send_result;
			uint8_t cmd = process_command();

			if (cmd == THUP){
				data[0] = 1;
				send_result = send_data_NRF24(data);
				if (send_result == OK) {
					outText("main.t1.txt", "OK");
				} else {
					outText("main.t1.txt", "ERR");
				}
			} else if (cmd == THDW) {
				data[0] = 2;
				send_result = send_data_NRF24(data);
				if (send_result == OK) {
					outText("main.t1.txt", "OK");
				} else {
					outText("main.t1.txt", "ERR");
				}
			} else if (cmd == RPUP){
				data[1] = 1;
				send_result = send_data_NRF24(data);
				if (send_result == OK) {
					// Можно чтото сделать
				} else {
					// Можно чтото сделать
				}
			} else if (cmd == RPDW) {
				data[1] = 2;
				send_result = send_data_NRF24(data);
				if (send_result == OK) {
					// Можно чтото сделать
				} else {
					// Можно чтото сделать
				  }
			} else if (cmd == RIUP){
				data[2] = 1;
				send_result = send_data_NRF24(data);
				if (send_result == OK) {
					// Можно чтото сделать
				} else {
					// Можно чтото сделать
				}
			} else if (cmd == RIDW) {
				data[2] = 2;
				send_result = send_data_NRF24(data);
				if (send_result == OK) {
					// Можно чтото сделать
				} else {
					// Можно чтото сделать
				  }
			} else if (cmd == RDUP){
				data[3] = 1;
				send_result = send_data_NRF24(data);
				if (send_result == OK) {
					// Можно чтото сделать
				} else {
					// Можно чтото сделать
				}
			} else if (cmd == RDDW) {
				data[3] = 2;
				send_result = send_data_NRF24(data);

				if (send_result == OK) {
					// Можно чтото сделать
				} else {
					// Можно чтото сделать
				  }
			} else if (cmd == PPUP){
				data[4] = 1;
				send_result = send_data_NRF24(data);
				if (send_result == OK) {
					// Можно чтото сделать
				} else {
					// Можно чтото сделать
				}
			} else if (cmd == PPDW) {
				data[4] = 2;
				send_result = send_data_NRF24(data);
				if (send_result == OK) {
					// Можно чтото сделать
				} else {
					// Можно чтото сделать
				  }
			} else if (cmd == PIUP){
				data[5] = 1;
				send_result = send_data_NRF24(data);
				if (send_result == OK) {
					// Можно чтото сделать
				} else {
					// Можно чтото сделать
				}
			} else if (cmd == PIDW) {
				data[5] = 2;
				send_result = send_data_NRF24(data);
				if (send_result == OK) {
					// Можно чтото сделать
				} else {
					// Можно чтото сделать
				  }
			} else if (cmd == PDUP){
				data[6] = 1;
				send_result = send_data_NRF24(data);
				if (send_result == OK) {
					// Можно чтото сделать
				} else {
					// Можно чтото сделать
				}
			} else if (cmd == PDDW) {
				data[6] = 2;
				send_result = send_data_NRF24(data);
				if (send_result == OK) {
					// Можно чтото сделать
				} else {
					// Можно чтото сделать
				  }
			} else if (cmd == YPUP){
				data[7] = 1;
				send_result = send_data_NRF24(data);
				if (send_result == OK) {
					// Можно чтото сделать
				} else {
					// Можно чтото сделать
				}
			} else if (cmd == YPDW) {
				data[7] = 2;
				send_result = send_data_NRF24(data);
				if (send_result == OK) {
					// Можно чтото сделать
				} else {
					// Можно чтото сделать
				  }
			} else if (cmd == YIUP){
				data[8] = 1;
				send_result = send_data_NRF24(data);
				if (send_result == OK) {
					// Можно чтото сделать
				} else {
					// Можно чтото сделать
				}
			} else if (cmd == YIDW) {
				data[8] = 2;
				send_result = send_data_NRF24(data);
				if (send_result == OK) {
					// Можно чтото сделать
				} else {
					// Можно чтото сделать
				  }
			} else if (cmd == YDUP){
				data[9] = 1;
				send_result = send_data_NRF24(data);
				if (send_result == OK) {
					// Можно чтото сделать
				} else {
					// Можно чтото сделать
				}
			} else if (cmd == YDDW) {
				data[9] = 2;
				send_result = send_data_NRF24(data);
				if (send_result == OK) {
					// Можно чтото сделать
				} else {
					// Можно чтото сделать
				  }
			}
			memset(data, 0, sizeof(data));
			command_ready = 0;
		}

		if(EXTI_0 == 1) //Если поступило сообщение на антенну NRF, то
		{
		    EXTI_0 = 0; //Сбрасываем флаг

			HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);  //Переключение светодиода для визуального контроля
			set_bit_reg_NRF24(STATUS, RX_DR);// Сбрасываем флаг успешного приема пакета в регистре статус
			LL_GPIO_ResetOutputPin(CSN_GPIO_Port,CSN_Pin ); // ChipSelect ставим в ноль
			SPI_Transfer(R_RX_PAYLOAD); // Посылаем команду на чтение приемного буфера NRF
			for (uint8_t i=0; i<31; i++){
				data_in[i] = SPI_Transfer(NOP); // Считываем 32 байта из приемного буфера NRF в data_in
			}
			LL_GPIO_SetOutputPin(CSN_GPIO_Port,CSN_Pin ); // Возвращаем ChipSelect в еденицу

			 if (data_in[0] == 0xAA) {
				 memcpy(&rx_packet1, data_in, sizeof(TelemetryPacket1)); // Если пришло сообщение с первым байтом АА, то копируем его в структуру TelemetryPacket1
				 // HAL_UART_Transmit(&huart1, data_in, 32, 100); // Отладочная информ  ация в USART1
			 }
			 if (data_in[0] == 0xBB) {
				 memcpy(&rx_packet2, data_in, sizeof(TelemetryPacket2)); // Если пришло сообщение с первым байтом BB, то копируем его в структуру TelemetryPacket2
				 //HAL_UART_Transmit(&huart1, data_in, 32, 100); // Отладочная информация в USART1
			 }
			 if (data_in[0] == 0xCC) {
				 memcpy(&rx_packet3, data_in, sizeof(TelemetryPacket3)); // Если пришло сообщение с первым байтом CC, то копируем его в структуру TelemetryPacket3
				 // HAL_UART_Transmit(&huart1, data_in, 32, 100); // Отладочная информация в USART1
			 }
			 if (data_in[0] == 0xDD) {
				 memcpy(&rx_packet4, data_in, sizeof(TelemetryPacket4)); // Если пришло сообщение с первым байтом DD, то копируем его в структуру TelemetryPacket4
				 // HAL_UART_Transmit(&huart1, data_in, 32, 100); // Отладочная информация в USART1
			 }
		}

		if (now - last_time >= INTERVAL_MS) {
		    last_time = now;
			//Вывод roll,pich,yow, throttle на главный экран
			outNumber("main.t2.txt", rx_packet1.roll);
			outNumber("main.t3.txt", rx_packet1.pitch);
			outNumber("main.t4.txt", rx_packet1.yaw);
			outNumber("main.t5.txt", rx_packet1.throttle);
			//Вывод PID ROLL на Nextion
			outNumber("ROLL.t0.txt", rx_packet2.RP);
			outNumber("ROLL.t1.txt", rx_packet2.RI);
			outNumber("ROLL.t2.txt", rx_packet2.RD);
			//Вывод PID PICH на Nextion
			outNumber("PICH.t0.txt", rx_packet3.PP);
			outNumber("PICH.t1.txt", rx_packet3.PI);
			outNumber("PICH.t2.txt", rx_packet3.PD);
			//Вывод PID YOW на Nextion
			outNumber("YOW.t0.txt", rx_packet4.YP);
			outNumber("YOW.t1.txt", rx_packet4.YI);
			outNumber("YOW.t2.txt", rx_packet4.YD);
		}


		}
}

/*************************************************************************************
								Обработка команды от Nextion
*************************************************************************************/
uint8_t process_command(void){
    /* Сравнение с командой "UP" */
    if (strcmp((char*)rx_buffer, "THUP") == 0)
    {
    	outText("t0.txt", "TakeUP");
    	return THUP;
    	command_ready = 0;
    }
    else if (strcmp((char*)rx_buffer, "THDW") == 0)
    {
    	outText("t0.txt", "DW");
    	return THDW;
    	command_ready = 0;
    }
    else if (strcmp((char*)rx_buffer, "RPUP") == 0)
    {
    	return RPUP;
    	command_ready = 0;
    }
    else if (strcmp((char*)rx_buffer, "RIUP") == 0)
    {
    	return RIUP;
    	command_ready = 0;
    }
    else if (strcmp((char*)rx_buffer, "RDUP") == 0)
    {
    	return RDUP;
    	command_ready = 0;
    }
    else if (strcmp((char*)rx_buffer, "RPDW") == 0)
    {
    	return RPDW;
    	command_ready = 0;
    }
    else if (strcmp((char*)rx_buffer, "RIDW") == 0)
    {
    	return RIDW;
    	command_ready = 0;
    }
    else if (strcmp((char*)rx_buffer, "RDDW") == 0)
    {
    	return RDDW;
    	command_ready = 0;
    }
    else if (strcmp((char*)rx_buffer, "PPUP") == 0)
    {
    	return PPUP;
    	command_ready = 0;
    }
    else if (strcmp((char*)rx_buffer, "PIUP") == 0)
    {
    	return PIUP;
    	command_ready = 0;
    }
    else if (strcmp((char*)rx_buffer, "PDUP") == 0)
    {
    	return PDUP;
    	command_ready = 0;
    }
    else if (strcmp((char*)rx_buffer, "PPDW") == 0)
    {
    	return PPDW;
    	command_ready = 0;
    }
    else if (strcmp((char*)rx_buffer, "PIDW") == 0)
    {
    	return PIDW;
    	command_ready = 0;
    }
    else if (strcmp((char*)rx_buffer, "PDDW") == 0)
    {
    	return PDDW;
    	command_ready = 0;
    }
    else if (strcmp((char*)rx_buffer, "YPUP") == 0)
    {
    	return YPUP;
    	command_ready = 0;
    }
    else if (strcmp((char*)rx_buffer, "YIUP") == 0)
    {
    	return YIUP;
    	command_ready = 0;
    }
    else if (strcmp((char*)rx_buffer, "YDUP") == 0)
    {
    	return YDUP;
    	command_ready = 0;
    }
    else if (strcmp((char*)rx_buffer, "YPDW") == 0)
    {
    	return YPDW;
    	command_ready = 0;
    }
    else if (strcmp((char*)rx_buffer, "YIDW") == 0)
    {
    	return YIDW;
    	command_ready = 0;
    }
    else if (strcmp((char*)rx_buffer, "YDDW") == 0)
    {
    	return YDDW;
    	command_ready = 0;
    }
    command_ready = 0;
    return 0;
}

