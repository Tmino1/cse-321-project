/*
* File: motor.h
* Setup and control of the motors
* owner - Travis
*/

#pragma once

#include "driver/gpio.h"
#include "driver/ledc.h"
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

void setupMotorDriver();

void writeMotors(int left, int right);

#ifdef __cplusplus
}
#endif
