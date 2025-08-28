#include "dht11.h"
#include <libopencm3/cm3/dwt.h>

static void delay_us(uint32_t us) {
    uint32_t start = DWT_CYCCNT;
    uint32_t cycles = (us * (SystemCoreClock / 1000000));
    while ((DWT_CYCCNT - start) < cycles);
}

static void set_pin_output(void) {
    gpio_set_mode(DHT11_PORT, GPIO_MODE_OUTPUT_50_MHZ, 
                 GPIO_CNF_OUTPUT_PUSHPULL, DHT11_PIN);
}

static void set_pin_input(void) {
    gpio_set_mode(DHT11_PORT, GPIO_MODE_INPUT, 
                 GPIO_CNF_INPUT_FLOAT, DHT11_PIN);
}

void dht11_init(void) {
    rcc_periph_clock_enable(RCC_GPIOB);
    gpio_set(DHT11_PORT, DHT11_PIN);
    
    // Enable DWT for microsecond delays
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

int dht11_read(float *temperature, float *humidity) {
    uint8_t data[5] = {0};
    uint32_t timeout;
    
    // Send start signal
    set_pin_output();
    gpio_clear(DHT11_PORT, DHT11_PIN);
    delay_us(18000);  // 18ms delay
    gpio_set(DHT11_PORT, DHT11_PIN);
    delay_us(40);
    
    // Switch to input mode
    set_pin_input();
    
    // Wait for response
    timeout = 10000;
    while (gpio_get(DHT11_PORT, DHT11_PIN)) {
        if (--timeout == 0) return -1;
        delay_us(1);
    }
    
    timeout = 10000;
    while (!gpio_get(DHT11_PORT, DHT11_PIN)) {
        if (--timeout == 0) return -1;
        delay_us(1);
    }
    
    timeout = 10000;
    while (gpio_get(DHT11_PORT, DHT11_PIN)) {
        if (--timeout == 0) return -1;
        delay_us(1);
    }
    
    // Read 40 bits of data
    for (int i = 0; i < 40; i++) {
        timeout = 10000;
        while (!gpio_get(DHT11_PORT, DHT11_PIN)) {
            if (--timeout == 0) return -1;
            delay_us(1);
        }
        
        uint32_t duration = 0;
        while (gpio_get(DHT11_PORT, DHT11_PIN)) {
            duration++;
            delay_us(1);
            if (duration > 100) return -1;
        }
        
        data[i/8] <<= 1;
        if (duration > 30) {  // If duration > 30μs, it's a 1
            data[i/8] |= 1;
        }
    }
    
    // Verify checksum
    if (data[4] != ((data[0] + data[1] + data[2] + data[3]) & 0xFF)) {
        return -1;
    }
    
    *humidity = data[0];
    *temperature = data[2];
    
    return 0;
}
