#include "MicroLan.h"
uint8_t temp = 0;
LL_GPIO_InitTypeDef GPIO_InitStruct = {0};
// Считывание логического уровня на линии
uint8_t Check_Lan(){

	__disable_irq();
	//Настройка пина тна вход с подтяжкой
	GPIO_InitStruct.Pin = Micro_Lan_Pin;
	GPIO_InitStruct.Mode = LL_GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = LL_GPIO_PULL_UP;
	uint8_t t = LL_GPIO_Init(Micro_Lan_GPIO_Port, &GPIO_InitStruct); //Считывание уровня

	__enable_irq();

	return t;
}

//#### определение константы временной задержки ####
#define delay_700_us				DWT_Delay(700);
#define delay_75_us					DWT_Delay(75);
#define delay_3_us					DWT_Delay(3);

//#### макроопределения ####
void Wire_UP(){
	GPIO_InitStruct.Pin = Micro_Lan_Pin;
	GPIO_InitStruct.Mode = LL_GPIO_MODE_FLOATING;			//Переключение линии на вход
	LL_GPIO_Init(Micro_Lan_GPIO_Port, &GPIO_InitStruct);	//Отключение внутреннего подтягивающего резистора (Чтобы не мешал, на всякий)
}
void Wire_DW(){
	 LL_GPIO_ResetOutputPin(Micro_Lan_GPIO_Port, Micro_Lan_Pin);	//установка низкого уровня

	 GPIO_InitStruct.Pin = Micro_Lan_Pin;
	 GPIO_InitStruct.Mode = LL_GPIO_MODE_OUTPUT;	//Перевод линии на выход
	 GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_MEDIUM;
	 GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
	 LL_GPIO_Init(Micro_Lan_GPIO_Port, &GPIO_InitStruct);
}
//Активная подтяжка
void Wire_UP_Power(){
	LL_GPIO_SetOutputPin(Micro_Lan_GPIO_Port, Micro_Lan_Pin);   //установка высокого уровня

	GPIO_InitStruct.Pin = Micro_Lan_Pin;
	GPIO_InitStruct.Mode = LL_GPIO_MODE_OUTPUT;	//Перевод линии на выход
	GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_MEDIUM;
	GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
	GPIO_InitStruct.Pull = LL_GPIO_PULL_UP; //Подтягивающий резистор еще включаем
	LL_GPIO_Init(Micro_Lan_GPIO_Port, &GPIO_InitStruct);
}

//#### Основной_код ####

//Инициализация сброса
uint8_t ResLAN(){
	Wire_DW();
	delay_700_us
	__disable_irq();
	Wire_UP();
	delay_75_us
	if(Check_Lan()){
		__enable_irq();
		return 1; // Если на линии 1 ,то нет датчика (код ошибки 1)
	}
	if(!Check_Lan()){
		delay_700_us;
	}
	if(Check_Lan()){
		__enable_irq();
		return 0; //Если на линии 1, то все хорошо
	}
	if(!Check_Lan()){
		__enable_irq();
		return 2; // Если на линии 0, то КЗ (код ошибки 2)
	}
	__enable_irq();
	return 3; // Неизвестная ошибка
	}

//Запись 0 в слот
void Slot_0(){
	__disable_irq();
	Wire_DW();
	delay_75_us
	Wire_UP();
	__enable_irq();
}

//Запись 1 в слот
void Slot_1(){
	__disable_irq();
	Wire_DW();
	delay_3_us
	Wire_UP();
	__enable_irq();
	delay_75_us
}

//Запись байта
void wr8LAN(uint8_t byte){
	for (uint8_t i = 0; i < 8; i++)
	{
		if(byte & 0x1) {Slot_1();} //отправляем 1 если младший бит в еденице
		if(!(byte & 0x1)) {Slot_0();} //отправляем 0 если младший бит в нуле
		byte =byte>>1;
	}
}

//Чтение слота
uint8_t Rd_Slot(){
	uint8_t t = 0;
	__disable_irq();
	Wire_DW();
	delay_3_us
	Wire_UP();
	delay_3_us
	delay_3_us
	delay_3_us
	t = Check_Lan();
	delay_75_us
	return t;
}

//Чтение байта данных
uint8_t rd8LAN(){
uint8_t byte = 0;

for (uint8_t i = 0; i < 8; i++){
	switch(Rd_Slot()){
						case 1:	byte = ((byte>>1) | 0x80); //отправляем 1 если младший бит в еденице
						break;
						case 0: byte = (byte>>1); //отправляем 0 если младший бит в нуле
						break;
					 }
}
return byte;
}
