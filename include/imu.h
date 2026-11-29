/*
 * imu.h - Imu driver and helpers
 *
 *
 * owner - TODO
 */

#pragma once

#include "tasks.h"

#ifdef __cplusplus
extern "C" {
#endif

extern QueueHandle_t dataTiltQueue;
extern QueueHandle_t dataVelocityQueue;

void imuTaskInit(void);

#ifdef __cplusplus
}
#endif