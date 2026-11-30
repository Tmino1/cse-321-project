/*
* File: encoder.h
* Setup and reading of the encoders
* owner - Travis
*/

#pragma once

#include <stdint.h>
#include "driver/gpio.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"

#ifdef __cplusplus
extern "C" {
#endif

// One snapshot of both encoder tick counts
typedef struct {
    int32_t left;
    int32_t right;
} EncoderSample;

// Function to setup the encoder driver and configure the GPIO pins for the encoders
void setupEncoders(void);

// Copy the current tick counts for both encoders into left and right
void readEncoders(int32_t *left, int32_t *right);

// Interrupt handlers for reading the encoder pulses
void leftEncoderPulse(void *unused);
void rightEncoderPulse(void *unused);

#ifdef __cplusplus
}
#endif
