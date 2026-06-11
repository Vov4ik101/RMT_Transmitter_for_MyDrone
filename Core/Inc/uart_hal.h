// uart_hal.h
#ifndef UART_HAL_H
#define UART_HAL_H

#include "loop.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>


// Основные функции
void UART_SendByte(UART_HandleTypeDef *huart, uint8_t data);
void UART_SendString(UART_HandleTypeDef *huart, const char* str);
void UART_SendInt(UART_HandleTypeDef *huart, int value);
void UART_SendFloat(UART_HandleTypeDef *huart, float value);
void UART_SendHex(UART_HandleTypeDef *huart, uint8_t value);
void UART_SendNewLine(UART_HandleTypeDef *huart);
uint8_t UART_Receive_Byte_Blocking(UART_HandleTypeDef *huart);
void print_array(UART_HandleTypeDef *huart, uint8_t array[], uint8_t size);
void print_reg(UART_HandleTypeDef *huart);

#endif
