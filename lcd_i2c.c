#include "lcd_i2c.h"

// extern biến I2C
extern I2C_HandleTypeDef hi2c1;

void Lcd_Ghi_Lenh(char lenh) {
    char data_u, data_l;
    uint8_t data_t[4];
    data_u = (lenh & 0xf0);
    data_l = ((lenh << 4) & 0xf0);
    data_t[0] = data_u | 0x0C;
    data_t[1] = data_u | 0x08;
    data_t[2] = data_l | 0x0C;
    data_t[3] = data_l | 0x08;
    HAL_I2C_Master_Transmit(&hi2c1, Dia_chi_LCD, (uint8_t *) data_t, 4, 100);
}

void Lcd_Ghi_Dulieu(char data) {
    char data_u, data_l;
    uint8_t data_t[4];
    data_u = (data & 0xf0);
    data_l = ((data << 4) & 0xf0);
    data_t[0] = data_u | 0x0D;
    data_t[1] = data_u | 0x09;
    data_t[2] = data_l | 0x0D;
    data_t[3] = data_l | 0x09;
    HAL_I2C_Master_Transmit(&hi2c1, Dia_chi_LCD, (uint8_t *) data_t, 4, 100);
}

void lcd_init(void) {
    Lcd_Ghi_Lenh(0x03);
    HAL_Delay(50);
    Lcd_Ghi_Lenh(0x02);
    HAL_Delay(50);
    Lcd_Ghi_Lenh(0x06);
    HAL_Delay(50);
    Lcd_Ghi_Lenh(0x0C);
    HAL_Delay(50);
    Lcd_Ghi_Lenh(0x28);
    HAL_Delay(50);
    Lcd_Ghi_Lenh(0x80);
}

void Lcd_Ghi_Chuoi(char *str) {
    while (*str) {
        Lcd_Ghi_Dulieu(*str++);
    }
}

void Lcd_xoa_manhinh(void) {
    Lcd_Ghi_Lenh(0x01);
    HAL_Delay(2);
}

void Lcd_gotoxy(uint8_t x, uint8_t y) {
    uint8_t address = (y == 0) ? (0x80 + x) : (0xC0 + x);
    Lcd_Ghi_Lenh(address);
    HAL_Delay(1);
}