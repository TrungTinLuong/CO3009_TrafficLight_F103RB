#include "lcd.h"
#include "main.h"

extern I2C_HandleTypeDef hi2c1;

#define LCD_RS_BIT     0x01
#define LCD_EN_BIT     0x04
#define LCD_BACKLIGHT  0x08

static void lcd_write_nibble(uint8_t nibble_hi, uint8_t mode) {
    uint8_t buf[2];
    uint8_t base = (nibble_hi & 0xF0) | mode | LCD_BACKLIGHT;
    buf[0] = base | LCD_EN_BIT;
    buf[1] = base;
    HAL_I2C_Master_Transmit(&hi2c1, LCD_I2C_ADDR, buf, 2, 20);
}

static void lcd_send_byte(uint8_t val, uint8_t mode) {
    uint8_t hi = val & 0xF0;
    uint8_t lo = (uint8_t)((val << 4) & 0xF0);
    uint8_t buf[4];
    buf[0] = hi | mode | LCD_BACKLIGHT | LCD_EN_BIT;
    buf[1] = hi | mode | LCD_BACKLIGHT;
    buf[2] = lo | mode | LCD_BACKLIGHT | LCD_EN_BIT;
    buf[3] = lo | mode | LCD_BACKLIGHT;
    HAL_I2C_Master_Transmit(&hi2c1, LCD_I2C_ADDR, buf, 4, 20);
}

static void lcd_send_cmd(uint8_t cmd) {
    lcd_send_byte(cmd, 0x00);
}

static void lcd_send_data(uint8_t data) {
    lcd_send_byte(data, LCD_RS_BIT);
}

void lcd_init(void) {
    HAL_Delay(50);
    lcd_write_nibble(0x30, 0x00);
    HAL_Delay(5);
    lcd_write_nibble(0x30, 0x00);
    HAL_Delay(1);
    lcd_write_nibble(0x30, 0x00);
    HAL_Delay(1);
    lcd_write_nibble(0x20, 0x00); // Che do 4-bit
    HAL_Delay(1);

    lcd_send_cmd(0x28); // 4-bit, 2 dong, font 5x8
    lcd_send_cmd(0x08); // Tat man hinh
    lcd_send_cmd(0x01); // Xoa man hinh
    HAL_Delay(2);
    lcd_send_cmd(0x06); // Tu dong tang con tro
    lcd_send_cmd(0x0C); // Bat man hinh, tat con tro nhap nhay
    HAL_Delay(2);
}

void lcd_clear(void) {
    lcd_print_line(0, "");
    lcd_print_line(1, "");
}

void lcd_set_cursor(uint8_t col, uint8_t row) {
    uint8_t addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
    lcd_send_cmd(addr);
}

void lcd_print_str(const char *str) {
    while (*str) {
        lcd_send_data((uint8_t)(*str));
        str++;
    }
}

void lcd_print_line(uint8_t row, const char *str) {
    char buf[17];
    uint8_t i = 0;
    while (i < 16 && str[i] != '\0') {
        buf[i] = str[i];
        i++;
    }
    while (i < 16) {
        buf[i] = ' ';
        i++;
    }
    buf[16] = '\0';

    lcd_set_cursor(0, row);
    lcd_print_str(buf);
}
