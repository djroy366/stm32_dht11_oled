#ifndef SSD1306_H
#define SSD1306_H

#include <libopencm3/stm32/i2c.h>

#define SSD1306_I2C I2C1
#define SSD1306_ADDR 0x3C

#define SSD1306_WIDTH 128
#define SSD1306_HEIGHT 64

void ssd1306_init(void);
void ssd1306_clear(void);
void ssd1306_display(void);
void ssd1306_draw_pixel(uint8_t x, uint8_t y, uint8_t color);
void ssd1306_draw_char(uint8_t x, uint8_t y, char ch);
void ssd1306_draw_string(uint8_t x, uint8_t y, const char *str);

#endif // SSD1306_H
