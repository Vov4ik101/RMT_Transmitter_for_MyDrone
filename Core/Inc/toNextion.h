#ifndef INC_TONEXTION_H_
#define INC_TONEXTION_H_

#include "loop.h"
#include"uart_hal.h"


void outText(char *component, char *text);
void outNumber(char *component, float number);
void print_float(float data);

#endif /* INC_TONEXTION_H_ */
