/*
 * config.h - contains all global variables
 *
 * Should only contain #define calls.
 * Owner: both
 */


/* PID knobs */
#define KP 1
#define KI 1
#define KD 1

/* Balance setpoint and IMU scaling */
#define TILT_SETPOINT_DEG 0.0f      // Angle (degrees) the robot balances at. Tune if the robot leans.
#define ACCEL_LSB_PER_G   16384.0f  // MPU6050 raw counts per 1 g at the default +/-2 g range

#define FALL_ANGLE_DEG 45.0f