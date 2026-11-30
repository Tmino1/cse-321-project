/*
 * imu.h - Imu driver and helpers
 *
 *
 * owner - TODO
 */
#include <MPU6050.h>
#include <I2Cdev.h>
extern MPU6050 mpu;

extern QueueHandle_t dataTiltQueue;
extern QueueHandle_t dataVelocityQueue;
extern QueueHandle_t pidTiltQueue;    // mailbox (length 1) for vPidTask