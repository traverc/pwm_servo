// From this example: peripherals/ledc/ledc_basic  
//https://github.com/espressif/esp-idf/tree/v5.5.1/examples/peripherals/ledc/ledc_basic

#include <stdio.h>
#include "driver/ledc.h"
#include "freertos/FreeRTOS.h"


#define LEDC_TIMER              LEDC_TIMER_0
#define LEDC_MODE               LEDC_LOW_SPEED_MODE
#define LEDC_OUTPUT_IO          (5) // Define the output GPIO
#define LEDC_CHANNEL            LEDC_CHANNEL_0
#define LEDC_DUTY_RES           LEDC_TIMER_13_BIT // Set duty resolution to 13 bits
#define LEDC_DUTY_MIN           (307) // Set duty to 3.75%. (2 ** 13) * 3.75% = 307.2
#define LEDC_DUTY_MAX           (532) // Set duty to 4.19%. (2 ** 13) * 4.19% = 343
#define LEDC_FREQUENCY          (50) // Frequency in Hertz. Set frequency at 50 Hz

void delay_ms(int t) {
    vTaskDelay(t /portTICK_PERIOD_MS);
}

static void example_ledc_init(void)
{
    // Prepare and then apply the LEDC PWM timer configuration
    ledc_timer_config_t ledc_timer = {
        .speed_mode       = LEDC_MODE,
        .duty_resolution  = LEDC_DUTY_RES,
        .timer_num        = LEDC_TIMER,
        .freq_hz          = LEDC_FREQUENCY,  // Set output frequency at 50 Hz
        .clk_cfg          = LEDC_AUTO_CLK
    };
    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

    // Prepare and then apply the LEDC PWM channel configuration
    ledc_channel_config_t ledc_channel = {
        .speed_mode     = LEDC_MODE,
        .channel        = LEDC_CHANNEL,
        .timer_sel      = LEDC_TIMER,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = LEDC_OUTPUT_IO,
        .duty           = 0, // Set duty to 0%
        .hpoint         = 0
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel));
}

void app_main(void)
{
// Set the LEDC peripheral configuration
    example_ledc_init();
    // Set duty to 3.75% (0 degrees)
    ESP_ERROR_CHECK(ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, LEDC_DUTY_MIN));
    // Update duty to apply the new value
    ESP_ERROR_CHECK(ledc_update_duty(LEDC_MODE, LEDC_CHANNEL));

//Now sweep from 0 to 67 degrees and back
while(1) {
    for(int duty_cycle=LEDC_DUTY_MIN; duty_cycle < LEDC_DUTY_MAX; duty_cycle +=14) {
    // Set duty cycle
    (ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, duty_cycle));
    // Update duty to apply the new value
    (ledc_update_duty(LEDC_MODE, LEDC_CHANNEL));
    delay_ms(17);
    }
    for(int duty_cycle=LEDC_DUTY_MAX ; duty_cycle > LEDC_DUTY_MIN; duty_cycle -=14) {
    // Set duty cycle
    (ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, duty_cycle));
    // Update duty to apply the new value
    (ledc_update_duty(LEDC_MODE, LEDC_CHANNEL));
    delay_ms(17);
    }
}

}