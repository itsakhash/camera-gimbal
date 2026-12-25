// Turns the MPU-6050's 14 data bytes into physical units. No hardware needed.
#pragma once
#include <stdint.h>

namespace mpu6050 {

constexpr float ACCEL_LSB_PER_G = 16384.0f;  // +/-2 g range
constexpr float GYRO_LSB_PER_DPS = 65.5f;    // +/-500 deg/s range

struct Sample {
    float ax, ay, az;  // g
    float gx, gy, gz;  // deg/s
};

// Each value is a signed 16-bit number, high byte first.
inline float signed16(const uint8_t* b) {
    return static_cast<float>(static_cast<int16_t>((b[0] << 8) | b[1]));
}

// b holds registers 0x3B to 0x48.
inline Sample decode(const uint8_t (&b)[14]) {
    Sample s;
    s.ax = signed16(b + 0) / ACCEL_LSB_PER_G;
    s.ay = signed16(b + 2) / ACCEL_LSB_PER_G;
    s.az = signed16(b + 4) / ACCEL_LSB_PER_G;
    s.gx = signed16(b + 8) / GYRO_LSB_PER_DPS;  // bytes 6-7 are temperature
    s.gy = signed16(b + 10) / GYRO_LSB_PER_DPS;
    s.gz = signed16(b + 12) / GYRO_LSB_PER_DPS;
    return s;
}

}  // namespace mpu6050
