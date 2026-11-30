#include "encoder.h"

static volatile int32_t leftTicks = 0;
static volatile int32_t rightTicks = 0;
static portMUX_TYPE encoderLock = portMUX_INITIALIZER_UNLOCKED;

void setupEncoders(void){
    // Configure GPIO pins for the encoders
    gpio_config_t inputs = {
        .pin_bit_mask = (1ULL << 10) | (1ULL << 11) |
                        (1ULL << 12) | (1ULL << 13),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    // Apply the configuration
    ESP_ERROR_CHECK(gpio_config(&inputs));
    // Install the GPIO ISR service. It can only be installed once, so if something
    // else (e.g. Arduino's attachInterrupt) already did, ESP_ERR_INVALID_STATE is fine.
    esp_err_t err = gpio_install_isr_service(0);
    if (err != ESP_OK && err != ESP_ERR_INVALID_STATE) {
        ESP_ERROR_CHECK(err);
    }
    // Add interrupt handlers for the encoder pins
    ESP_ERROR_CHECK(gpio_isr_handler_add(
        GPIO_NUM_10, leftEncoderPulse, NULL));
    // Add interrupt handlers for the encoder pins
    ESP_ERROR_CHECK(gpio_isr_handler_add(
        GPIO_NUM_12, rightEncoderPulse, NULL));
    // Set the interrupt type for the encoder pins to trigger on the rising edge
    ESP_ERROR_CHECK(gpio_set_intr_type(
        GPIO_NUM_10, GPIO_INTR_POSEDGE));
    // Set the interrupt type for the encoder pins to trigger on the rising edge
    ESP_ERROR_CHECK(gpio_set_intr_type(
        GPIO_NUM_12, GPIO_INTR_POSEDGE));
}

// Safe copy of the current tick counts for both encoders into left and right   
void readEncoders(int32_t *left, int32_t *right){
    portENTER_CRITICAL(&encoderLock);
    *left = leftTicks;
    *right = rightTicks;
    portEXIT_CRITICAL(&encoderLock);
}

// Count one pulse on channel A. Channel B decides the direction.
void IRAM_ATTR leftEncoderPulse(void *unused){
    portENTER_CRITICAL_ISR(&encoderLock);
    leftTicks += gpio_get_level(GPIO_NUM_11) ? -1 : 1;
    portEXIT_CRITICAL_ISR(&encoderLock);
}

void IRAM_ATTR rightEncoderPulse(void *unused){
    portENTER_CRITICAL_ISR(&encoderLock);
    rightTicks += gpio_get_level(GPIO_NUM_13) ? -1 : 1;
    portEXIT_CRITICAL_ISR(&encoderLock);
}
