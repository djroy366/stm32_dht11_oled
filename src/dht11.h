#ifndef DHT11_H
#define DHT11_H

#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>

#define DHT11_PORT GPIOB
#define DHT11_PIN  GPIO8

void dht11_init(void);
int dht11_read(float *temperature, float *humidity);

#endif // DHT11_H
