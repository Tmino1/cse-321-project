/*
* File: motor.h
* Setup and control of the motors
* owner - Travis
*/

#include "driver/gpio.h"
#include "driver/ledc.h"
#include "esp_err.h"

void setupMotorDriver();

void writeMotors(int left, int right);