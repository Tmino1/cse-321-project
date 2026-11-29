#include <Arduino.h>
#include <Wire.h>
#include <stdarg.h>
#include <stdio.h>

extern "C" {
#include "driver_mpu6050_interface.h"

uint8_t mpu6050_interface_iic_init(void)
{
    Wire.begin();
    return 0;
}

uint8_t mpu6050_interface_iic_deinit(void)
{
    Wire.end();
    return 0;
}

uint8_t mpu6050_interface_iic_read(uint8_t addr, uint8_t reg, uint8_t *buf, uint16_t len)
{
    uint8_t a = addr >> 1;        // 8-bit write address -> 7-bit address
    Wire.beginTransmission(a);
    Wire.write(reg);
    if (Wire.endTransmission(false) != 0) return 1;
    if (Wire.requestFrom(a, (size_t)len) != len) return 1;
    for (uint16_t i = 0; i < len; i++) buf[i] = Wire.read();
    return 0;
}

uint8_t mpu6050_interface_iic_write(uint8_t addr, uint8_t reg, uint8_t *buf, uint16_t len)
{
    Wire.beginTransmission(addr >> 1);
    Wire.write(reg);
    Wire.write(buf, len);
    return (Wire.endTransmission() == 0) ? 0 : 1;
}

void mpu6050_interface_delay_ms(uint32_t ms)
{
    delay(ms);
}

void mpu6050_interface_debug_print(const char *const fmt, ...)
{
    char s[256];
    va_list args;
    va_start(args, fmt);
    vsnprintf(s, sizeof(s), fmt, args);
    va_end(args);
    Serial.print(s);
}

void mpu6050_interface_receive_callback(uint8_t type)
{
    (void)type;                   // not using interrupts yet
}

void mpu6050_interface_dmp_tap_callback(uint8_t count, uint8_t direction)
{
    (void)count;
    (void)direction;
}

void mpu6050_interface_dmp_orient_callback(uint8_t orientation)
{
    (void)orientation;
}
}