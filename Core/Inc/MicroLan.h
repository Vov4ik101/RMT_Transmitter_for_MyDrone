/*
 * MicroLan.h
 *
 *  Created on: Jun 18, 2026
 *      Author: admin
 */

#ifndef INC_MICROLAN_H_
#define INC_MICROLAN_H_
#include "main.h"

uint8_t ResLAN();			// Инициализация импульса сброса
void wr8LAN(uint8_t byte);	// Записать байт на линию
void wr1LAN(uint8_t bit);	//Считать байт с линии
uint8_t rd8LAN();


#endif /* INC_MICROLAN_H_ */
