// uart_hal.c
#include "uart_hal.h"
//Печать одного байта
void UART_SendByte(UART_HandleTypeDef *huart, uint8_t data) {
    HAL_UART_Transmit(huart, &data, 1, 100);
}

//Печать строки
void UART_SendString(UART_HandleTypeDef *huart, const char* str) {
    HAL_UART_Transmit(huart, (uint8_t*)str, strlen(str), 100);
}

//Печать целого десятичного числа
void UART_SendInt(UART_HandleTypeDef *huart, int value) {
    char buffer[16];
    sprintf(buffer, "%d", value);
    UART_SendString(huart, buffer);
}

//Печать с плавающей точкой
void UART_SendFloat(UART_HandleTypeDef *huart, float value) {
    char buffer[32];
    sprintf(buffer, "%.2f", value);
    UART_SendString(huart, buffer);
}

//Печать в формате HEX
void UART_SendHex(UART_HandleTypeDef *huart, uint8_t value) {
    char buffer[8];
    sprintf(buffer, "0x%02X", value);
    UART_SendString(huart, buffer);
}

//Перевод на новую строку
void UART_SendNewLine(UART_HandleTypeDef *huart) {
    UART_SendString(huart, "\r\n");
}

//Блокирующая ф-ция ожидающая прихода байта
uint8_t UART_Receive_Byte_Blocking(UART_HandleTypeDef *huart) {
    uint8_t data;

    // HAL_MAX_DELAY означает "ждать вечно"
    HAL_UART_Receive(huart, &data, 1, HAL_MAX_DELAY);

    return data;
}

// Печать массива в шестнадцетиричных числах
void print_array(UART_HandleTypeDef *huart, uint8_t array[], uint8_t size){
	for (uint8_t i=0; i<size; i++){
		UART_SendHex(huart, array[i]);
		UART_SendString(huart, " ");
	}
}

//Печать регистров
void print_reg(UART_HandleTypeDef *huart){
	UART_SendString (huart, "STATUS: ");
	UART_SendHex(huart, read_reg_NRF24(STATUS));

	UART_SendNewLine(huart);
	UART_SendString(huart, "OBSERVE_TX: ");
	UART_SendHex(huart, read_reg_NRF24(OBSERVE_TX));

	UART_SendNewLine(huart);
	UART_SendString(huart, "FIFO_STATUS: ");
	UART_SendHex(huart, read_reg_NRF24(FIFO_STATUS));
	UART_SendNewLine(huart);
	UART_SendString(huart, "CONFIG: ");
	UART_SendHex(huart, read_reg_NRF24(CONFIG));
	UART_SendNewLine(huart);
}
