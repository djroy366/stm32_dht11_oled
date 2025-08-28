#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/cm3/nvic.h>
#include <libopencm3/cm3/systick.h>

#include <FreeRTOS.h>
#include <task.h>
#include <queue.h>

#include "dht11.h"
#include "ssd1306.h"

// FreeRTOS tasks
static void vSensorTask(void *pvParameters);
static void vDisplayTask(void *pvParameters);

// Message queue for sensor data
QueueHandle_t xSensorQueue;

// Sensor data structure
typedef struct {
    float temperature;
    float humidity;
} SensorData_t;

// Systick handler for FreeRTOS
void sys_tick_handler(void) {
    xPortSysTickHandler();
}

// Systick initialization
static void systick_setup(void) {
    systick_set_clocksource(STK_CSR_CLKSOURCE_AHB);
    systick_set_reload(rcc_ahb_frequency / configTICK_RATE_HZ - 1);
    systick_interrupt_enable();
    systick_counter_enable();
}

int main(void) {
    // Clock setup
    rcc_clock_setup_in_hse_8mhz_out_72mhz();
    
    // Initialize systick for FreeRTOS
    systick_setup();
    
    // Initialize peripherals
    dht11_init();
    ssd1306_init();
    
    // Create message queue
    xSensorQueue = xQueueCreate(5, sizeof(SensorData_t));
    
    // Create tasks
    xTaskCreate(vSensorTask, "Sensor", 256, NULL, 2, NULL);
    xTaskCreate(vDisplayTask, "Display", 256, NULL, 1, NULL);
    
    // Start scheduler
    vTaskStartScheduler();
    
    // Should never reach here
    while (1);
    return 0;
}

// Rest of your main.c remains the same...
