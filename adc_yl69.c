#include "adc_yl69.h"
#include "lcd_i2c.h"
#include <stdio.h>

static ADC_HandleTypeDef* yl69_hadc = NULL;

void YL69_Init(ADC_HandleTypeDef* hadc) {
    yl69_hadc = hadc;
}

float Doc_Do_Am(void) {
    HAL_ADC_Start(yl69_hadc);
    HAL_ADC_PollForConversion(yl69_hadc, 100);
    uint32_t adc_value = HAL_ADC_GetValue(yl69_hadc);
    HAL_ADC_Stop(yl69_hadc);

    float doam = (1.0f - (adc_value / 4095.0f)) * 100.0f;

    if (doam < 0.0f) doam = 0.0f;
    if (doam > 100.0f) doam = 100.0f;

    return doam;
}

void Hien_Thi_Do_Am(float doam) {
    char buff[30];
    sprintf(buff, "Do am dat: %.2f%%", doam);
    Lcd_gotoxy(0, 1);
    Lcd_Ghi_Chuoi(buff);
}

void Dieu_Khien_Bom(float doam) {
    if (doam < 40.0f) {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_SET);
        Lcd_gotoxy(0, 0);
        Lcd_Ghi_Chuoi("Do am thap.Pump ON!");
    } else {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_RESET);
        Lcd_gotoxy(0, 0);
        Lcd_Ghi_Chuoi("Do am OK.Pump OFF.");
    }
}

void Dieu_Khien_Bom_Lien_Tuc(void) {
    float doam = Doc_Do_Am();
    if (doam < 40.0f) {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_SET);
    } else {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_RESET);
    }
}

