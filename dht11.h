#ifndef __DHT11_H__
#define __DHT11_H__

#include "stm32f1xx_hal.h"

void DHT11_Init(TIM_HandleTypeDef* htim);
void delay_us(uint16_t us);
void DHT11_Start(void);
uint8_t DHT11_Check_Response(void);
uint8_t DHT11_Read_Byte(void);

#endif

