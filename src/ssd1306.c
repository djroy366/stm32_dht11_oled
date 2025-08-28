#include "ssd1306.h"
#include "fonts.h"
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>

static uint8_t buffer[SSD1306_WIDTH * SSD1306_HEIGHT / 8];

static void i2c_write(uint8_t reg, uint8_t data) {
    i2c_transfer7(SSD1306_I2C, SSD1306_ADDR, &reg, 1, NULL, 0);
    i2c_transfer7(SSD1306_I2C, SSD1306_ADDR, &data, 1, NULL, 0);
}

static void i2c_write_buffer(void) {
    uint8_t reg = 0x40; // Data mode
    i2c_transfer7(SSD1306_I2C, SSD1306_ADDR, &reg, 1, buffer, sizeof(buffer));
}

void ssd1306_init(void) {
    rcc_periph_clock_enable(RCC_GPIOB);
    rcc_periph_clock_enable(RCC_I2C1);
    
    // Configure I2C pins
    gpio_set_mode(GPIOB, GPIO_MODE_OUTPUT_50_MHZ, 
                 GPIO_CNF_OUTPUT_ALTFN_OPENDRAIN, GPIO7 | GPIO6);
    
    i2c_peripheral_disable(SSD1306_I2C);
    i2c_set_clock_frequency(SSD1306_I2C, I2C_CR2_FREQ_36MHZ);
    i2c_set_fast_mode(SSD1306_I2C);
    i2c_set_ccr(SSD1306_I2C, 0x1E);
    i2c_set_trise(SSD1306_I2C, 0x0B);
    i2c_set_dutycycle(SSD1306_I2C, I2C_CCR_DUTY_DIV2);
    i2c_peripheral_enable(SSD1306_I2C);
    
    // Initialize OLED
    i2c_write(0x00, 0xAE); // Display OFF
    i2c_write(0x00, 0xD5); // Set display clock divide ratio/oscillator frequency
    i2c_write(0x00, 0x80);
    i2c_write(0x00, 0xA8); // Set multiplex ratio
    i2c_write(0x00, 0x3F);
    i2c_write(0x00, 0xD3); // Set display offset
    i2c_write(0x00, 0x00);
    i2c_write(0x00, 0x40); // Set display start line
    i2c_write(0x00, 0x8D); // Charge pump
    i2c_write(0x00, 0x14);
    i2c_write(0x00, 0x20); // Memory mode
    i2c_write(0x00, 0x00);
    i2c_write(0x00, 0xA1); // Segment remap
    i2c_write(0x00, 0xC8); // COM output scan direction
    i2c_write(0x00, 0xDA); // Set COM pins hardware configuration
    i2c_write(0x00, 0x12);
    i2c_write(0x00, 0x81); // Set contrast control
    i2c_write(0x00, 0xCF);
    i2c_write(0x00, 0xD9); // Set pre-charge period
    i2c_write(0x00, 0xF1);
    i2c_write(0x00, 0xDB); // Set VCOMH deselect level
    i2c_write(0x00, 0x40);
    i2c_write(0x00, 0xA4); // Entire display ON
    i2c_write(0x00, 0xA6); // Set normal display
    i2c_write(0x00, 0xAF); // Display ON
    
    ssd1306_clear();
}

void ssd1306_clear(void) {
    for (int i = 0; i < sizeof(buffer); i++) {
        buffer[i] = 0;
    }
}

void ssd1306_display(void) {
    i2c_write(0x00, 0x21); // Set column address
    i2c_write(0x00, 0x00);
    i2c_write(0x00, 0x7F);
    i2c_write(0x00, 0x22); // Set page address
    i2c_write(0x00, 0x00);
    i2c_write(0x00, 0x07);
    
    i2c_write_buffer();
}

void ssd1306_draw_pixel(uint8_t x, uint8_t y, uint8_t color) {
    if (x >= SSD1306_WIDTH || y >= SSD1306_HEIGHT) return;
    
    if (color) {
        buffer[x + (y / 8) * SSD1306_WIDTH] |= (1 << (y % 8));
    } else {
        buffer[x + (y / 8) * SSD1306_WIDTH] &= ~(1 << (y % 8));
    }
}

void ssd1306_draw_char(uint8_t x, uint8_t y, char ch) {
    if (x >= SSD1306_WIDTH - 7 || y >= SSD1306_HEIGHT - 7) return;
    
    for (int i = 0; i < 5; i++) {
        uint8_t line = font[(ch - 32) * 5 + i];
        for (int j = 0; j < 8; j++) {
            if (line & 0x1) {
                ssd1306_draw_pixel(x + i, y + j, 1);
            }
            line >>= 1;
        }
    }
}

void ssd1306_draw_string(uint8_t x, uint8_t y, const char *str) {
    while (*str) {
        ssd1306_draw_char(x, y, *str++);
        x += 6;
        if (x >= SSD1306_WIDTH - 6) {
            x = 0;
            y += 8;
        }
    }
}
