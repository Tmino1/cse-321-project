/**
 * This is the ImuTask, its only purpose is to read from the Imu and filter out any noise
 */
#include "tasks.h"
#include "driver_mpu6050_basic.h"

/* Conversion from g / dps back to raw-style units, so the rest of your code sees
 * the same scale as before. These assume +/-2 g and +/-250 dps. Check the range
 * macros in driver_mpu6050_basic.h and adjust if the defaults differ. */
#define ACCEL_LSB_PER_G     16384.0f
#define GYRO_LSB_PER_DPS    131.0f

#define AX_offset    0.102f
#define AY_offset    0.001f
#define GX_offset  (-13.63f)
#define GY_offset  (-4.39f)
#define GZ_offset  (-0.03f)

int16_t ax, ay, az;     // accelerometer axis measurements
int16_t gx, gy, gz;     // gyroscope axis measurements

// IMU measurements after being filtered
int16_t filtered_ax, filtered_ay, filtered_az;
int16_t filtered_gx, filtered_gy, filtered_gz;

// queues for sharing values with other tasks (created in imuTaskInit)
QueueHandle_t dataTiltQueue = NULL;
QueueHandle_t dataVelocityQueue = NULL;

void imuTaskInit(void)
{
    dataTiltQueue = xQueueCreate(1, sizeof(int16_t));
    dataVelocityQueue = xQueueCreate(1, sizeof(int16_t));   //we only need to send one value at a time to other tasks so a size of 1 should be fine

    if (mpu6050_basic_init(MPU6050_ADDRESS_AD0_LOW) != 0) {
        /* init failed: check wiring and the I2C address */
    }
}

/* reads the IMU and stores the values in ax..gz */
static void readImu(void)
{
    float g[3];
    float dps[3];

    if (mpu6050_basic_read(g, dps) == 0) {
        ax = (int16_t)((g[0] - AX_offset)* ACCEL_LSB_PER_G);
        ay = (int16_t)((g[1] - AY_offset)* ACCEL_LSB_PER_G);
        az = (int16_t)(g[2]* ACCEL_LSB_PER_G);

        gx = (int16_t)((dps[0] - GX_offset) * GYRO_LSB_PER_DPS);
        gy = (int16_t)((dps[1] - GY_offset) * GYRO_LSB_PER_DPS);
        gz = (int16_t)((dps[2] - GZ_offset) * GYRO_LSB_PER_DPS);
    }
}

void vImuTask(void *pvParameters)
{
    // initial readings seed the filtered variables
    readImu();
    filtered_ax = ax;  filtered_ay = ay;  filtered_az = az;
    filtered_gx = gx;  filtered_gy = gy;  filtered_gz = gz;

    while (1) {
        readImu();

        /* software low pass filter: new = 75% old + 25% measured */
        filtered_ax = 0.75f * filtered_ax + 0.25f * ax;
        filtered_ay = 0.75f * filtered_ay + 0.25f * ay;
        filtered_az = 0.75f * filtered_az + 0.25f * az;

        filtered_gx = 0.75f * filtered_gx + 0.25f * gx;
        filtered_gy = 0.75f * filtered_gy + 0.25f * gy;
        filtered_gz = 0.75f * filtered_gz + 0.25f * gz;

        xQueueOverwrite(dataTiltQueue, &filtered_ax);
        xQueueOverwrite(dataVelocityQueue, &filtered_gy); //the queue overwrites should make it so other tasks get the latest value read
        

        /*for testing purposes*/
        mpu6050_interface_debug_print("a: %6d %6d %6d  g: %6d %6d %6d\n", filtered_ax, filtered_ay, filtered_az, filtered_gx, filtered_gy, filtered_gz);

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}