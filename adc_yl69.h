#ifndef __ADC_YL69_H__
#define __ADC_YL69_H__

#include "stm32f1xx_hal.h"

void YL69_Init(ADC_HandleTypeDef* hadc);
float Doc_Do_Am(void);
void Hien_Thi_Do_Am(float doam);
void Dieu_Khien_Bom(float doam);
void Dieu_Khien_Bom_Lien_Tuc(void);

#endif

