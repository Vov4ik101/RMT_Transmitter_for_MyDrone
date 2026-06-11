#include "toNextion.h"
#include <stdio.h>
extern UART_HandleTypeDef huart3;
/*****************************************************
			ОТПРАВКА ЗАКРЫВАЮЩИХ БАЙТ 0xFF
*****************************************************/
void sendFFFFFF(void){
	UART_SendByte(&huart3, 0xFF);
	UART_SendByte(&huart3, 0xFF);
	UART_SendByte(&huart3, 0xFF);
}

/*****************************************************
  ПЕЧАТЬ СТРОКИ (без конвертации в таблицу ISO8859-5)
*****************************************************/
void print_string(char *string){
	while(*string) UART_SendByte(&huart3, *string++);	// Пока разыменованное значение не ноль, отправлять через UART
}

/*****************************************************
  ПЕЧАТЬ СТРОКИ (c конвертацией в таблицу ISO8859-5)
*****************************************************/
void print_string_ISO8859(char *string){
	uint8_t temp;
	while(*string){
		temp = *string++;
		if (temp >= 0xC0) temp -= 0x10;	// Для конвертации из windows-1251 в ISO8859-5
		UART_SendByte(&huart3, temp);
	}
}

/*****************************************************
				ПЕЧАТЬ ДЕСЯТИЧНЫХ ЧИСЕЛ
*****************************************************/
void print_dec(uint16_t data)
{
	uint8_t num;	// вспомогательная переменная
	for(num=0; data >= 10000; num++) data -= 10000;	// Выделение десятков тысяч в переменной num
	UART_SendByte(&huart3, num + '0');							// Печать десятков тысяч в ASCII
	for(num=0; data >= 1000; num++) data -= 1000;	// Выделение тысяч в переменной num
	UART_SendByte(&huart3, num + '0');							// Печать тысяч в ASCII
	for(num=0; data >= 100; num++) data -= 100;		// Выделение сотен в переменной num
	UART_SendByte(&huart3, num + '0');							// Печать сотен в ASCII
	for(num=0; data >= 10; num++) data -= 10;		// Выделение десятков в переменной num
	UART_SendByte(&huart3, num + '0');							// Печать десятков в ASCII
	UART_SendByte(&huart3, data + '0');							// Печать единиц в ASCII
}

/*****************************************************
				ПЕЧАТЬ ЧИСЕЛ C ТОЧКОЙ
*****************************************************/
void print_float(float data)
{
	    char buffer[32];
	    sprintf(buffer, "%.2f", data);
	    UART_SendString(&huart3, buffer);
}

/*****************************************************
			Изменение текстового атрибута
*****************************************************/
void outText(char *component, char *text){
	print_string(component);	// Отправка имени компонента и атрибута
	print_string("=\"");		// Открывающая двойная ковычка
	//print_string(text);		// Печать текста без конвертации
	print_string_ISO8859(text);	// Печать текста с конвертацией в таблицу ISO8859-5
	print_string("\"");			// Закрывающая двойная ковычка
	sendFFFFFF();				// Три байта 0xFF
}

/*****************************************************
			Изменение числового атрибута
*****************************************************/
void outNumber(char *component, float number){
	print_string(component);	// Отправка имени компонента и атрибута
	print_string("=\"");		// Открывающая двойная ковычка
	print_float(number);			// Печать 16-разрядного числа
	print_string("\"");			// Закрывающая двойная ковычка
	sendFFFFFF();				// Три байта 0xFF
}
