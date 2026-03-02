#ifndef __LCD_I2C_H__
#define __LCD_I2C_H__

#include "stm32f1xx_hal.h"  // Đổi theo dòng chip nếu cần

#define Dia_chi_LCD 0x4E

void lcd_init(void);
void Lcd_Ghi_Lenh(char lenh);
void Lcd_Ghi_Dulieu(char data);
void Lcd_Ghi_Chuoi(char *str);
void Lcd_xoa_manhinh(void);
void Lcd_gotoxy(uint8_t x, uint8_t y);

#endif