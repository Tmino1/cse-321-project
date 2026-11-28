#include "motor.h"

/* Setup the motor driver. Only called once at startup. */
void setupMotorDriver(void){
    /* GPIO14 controls SLP. Keep the driver disabled during setup. */
    ESP_ERROR_CHECK(gpio_reset_pin(GPIO_NUM_14));
    ESP_ERROR_CHECK(gpio_set_level(GPIO_NUM_14, 0));
    ESP_ERROR_CHECK(gpio_set_direction(GPIO_NUM_14, GPIO_MODE_OUTPUT));

    /* Configure timer 0 for 20 kHz, 8-bit PWM. */
    ledc_timer_config_t timer = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .duty_resolution = LEDC_TIMER_8_BIT,
        .timer_num = LEDC_TIMER_0,
        .freq_hz = 20000,
        .clk_cfg = LEDC_AUTO_CLK
    };

    ESP_ERROR_CHECK(ledc_timer_config(&timer));

    /* Left AIN1/AIN2 = GPIO4/5; right BIN1/BIN2 = GPIO6/7. */
    const int motorPins[4] = {4, 5, 6, 7};

    for (int i = 0; i < 4; i++) {
        ledc_channel_config_t channel = {
            .gpio_num = motorPins[i],
            .speed_mode = LEDC_LOW_SPEED_MODE,
            .channel = (ledc_channel_t)i,
            .intr_type = LEDC_INTR_DISABLE,
            .timer_sel = LEDC_TIMER_0,
            .duty = 0,
            .hpoint = 0
        };

        ESP_ERROR_CHECK(ledc_channel_config(&channel));
    }
}

/* Write the motor speeds. The left and right values are in the range [-255, 255]. */
void writeMotors(int left, int right){
    if (left > 255) left = 255;
    if (left < -255) left = -255;
    if (right > 255) right = 255;
    if (right < -255) right = -255;

    unsigned int duty[4] = {
        left  > 0 ?  left  : 0,  /* Left forward */
        left  < 0 ? -left  : 0,  /* Left reverse */
        right > 0 ?  right : 0,  /* Right forward */
        right < 0 ? -right : 0   /* Right reverse */
    };

    for (int i = 0; i < 4; i++) {
        ESP_ERROR_CHECK(ledc_set_duty(
            LEDC_LOW_SPEED_MODE, (ledc_channel_t)i, duty[i]));

        ESP_ERROR_CHECK(ledc_update_duty(
            LEDC_LOW_SPEED_MODE, (ledc_channel_t)i));
    }

    /* Enable the driver when either motor is commanded to move. */
    ESP_ERROR_CHECK(gpio_set_level(
        GPIO_NUM_14, left != 0 || right != 0));
}