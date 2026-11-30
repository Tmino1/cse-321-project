#include <pid.h>
#include <Arduino.h>
#include <config.h>
#include <task.h>
#include <FreeRTOS.h>
#include <math.h>
#include "freertos/queue.h"
#include "motor.h"
#include "encoder.h"

// Mailbox (length-1 queue) holding the newest filtered accelerometer X reading
// (raw int16 counts). vImuTask writes it with xQueueOverwrite; we only peek.
// Defined in vImuTask.cpp on the IMUTask branch.
extern QueueHandle_t pidTiltQueue;

QueueHandle_t errorQueue   = NULL;
QueueHandle_t encoderQueue = NULL;
QueueHandle_t effortQueue  = NULL;

float clamp_min = -255.0f; // Matches the writeMotors() range
float clamp_max = 255.0f;
int64_t pid_task_period_ms = 10;

float previous_error = 0.0; // Store the previous error for derivative calculation

float get_effort(float error, float dt) {
    // Implementation for calculating PID efforts
    float effort = 0.0;

    float integral = 0.0f;
    float derivative = 0.0f;

    // On the first call (or if the clock didn't advance) dt is 0, and dividing by it
    // gives inf/NaN. Skip I and D that cycle and run P only.
    if (dt > 0.0f) {
        integral = error * dt; // Integral term
        derivative = (error - previous_error) / dt; // Derivative term
    }
    
    float ep = error * KP; // Proportional term
    float ei = integral * KI; // Integral term
    float ed = derivative * KD; // Derivative term  

    effort = ep + ei + ed; // Total effort

    previous_error = error; // Update the previous error for the next iteration

    // Clamp the effort to the specified range
    if (effort < clamp_min) {
        effort = clamp_min;
    } else if (effort > clamp_max) {
        effort = clamp_max;
    }

    return effort;
}

float get_dt(void) {
    static int64_t previous_time = 0;
    int64_t nowtime = esp_timer_get_time();

    if (previous_time == 0) {
        previous_time = nowtime;
        return 0.0f;  // No previous call yet.
    }

    float dt = (nowtime - previous_time) / 1000000.0f;
    previous_time = nowtime;

    return dt;  // Seconds.
}

float get_error(void) {
    // Last known tilt, kept between calls
    static float tilt_deg = 0.0f;
    int16_t ax;

    // Peek copies the newest reading without removing it. If the IMU hasn't
    // sent anything yet, tilt_deg keeps its last value.
    if (pidTiltQueue != NULL && xQueuePeek(pidTiltQueue, &ax, 0) == pdTRUE) {
        // Convert raw counts to g, clamped to [-1, 1] so asinf stays valid
        float g = ax / ACCEL_LSB_PER_G;
        if (g > 1.0f) g = 1.0f;
        if (g < -1.0f) g = -1.0f;

        // When tilted by angle theta, gravity along X is sin(theta) g
        tilt_deg = asinf(g) * (180.0f / (float)M_PI);
    }

    return TILT_SETPOINT_DEG - tilt_deg;  // Degrees away from upright (sign follows the IMU X axis)
}

void vPidTask(void *pvParameters) {
    float dt = 0.0f;
    float error = 0.0f;
    float effort = 0.0f;
    EncoderSample enc;

    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(pid_task_period_ms));

        dt = get_dt();
        error = get_error();
        effort = get_effort(error, dt);

        // If the robot has fallen over, stop driving the wheels
        if (fabsf(error) > FALL_ANGLE_DEG) {
            effort = 0.0f;
        }

        // Same effort to both wheels: drive under the robot to catch the lean
        writeMotors((int)effort, (int)effort);

        readEncoders(&enc.left, &enc.right);

        // Timeout 0: if the log task falls behind, drop this sample instead of
        // delaying the control loop
        xQueueSendToBack(errorQueue,   &error,  0);
        xQueueSendToBack(encoderQueue, &enc,    0);
        xQueueSendToBack(effortQueue,  &effort, 0);
    }
}

void createPidQueues(void) {
    errorQueue   = xQueueCreate(PID_QUEUE_LENGTH, sizeof(float));
    encoderQueue = xQueueCreate(PID_QUEUE_LENGTH, sizeof(EncoderSample));
    effortQueue  = xQueueCreate(PID_QUEUE_LENGTH, sizeof(float));

    // Halt right away if there wasn't enough memory
    configASSERT(errorQueue != NULL);
    configASSERT(encoderQueue != NULL);
    configASSERT(effortQueue != NULL);
}
