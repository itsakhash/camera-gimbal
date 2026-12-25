// ESP32-S3 + MPU-6050: prints roll and pitch over the COM port.
#include <Arduino.h>
#include <Wire.h>
#include <math.h>
#include "mpu6050.h"
#include "tilt.h"

constexpr int PIN_SDA = 8;
constexpr int PIN_SCL = 9;
constexpr uint8_t MPU_ADDR = 0x68;
constexpr uint32_t PERIOD_US = 5000;         // 200 Hz
constexpr int CALIBRATION_SAMPLES = 400;

using mpu6050::Sample;

tilt::ComplementaryFilter filter(0.5f);
float biasX = 0, biasY = 0, biasZ = 0;

bool writeReg(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(reg);
    Wire.write(value);
    return Wire.endTransmission() == 0;
}

bool readSample(Sample& s) {
    uint8_t b[14];
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(static_cast<uint8_t>(0x3B));
    if (Wire.endTransmission(false) != 0) return false;
    if (Wire.requestFrom(MPU_ADDR, static_cast<uint8_t>(sizeof b)) != sizeof b) return false;
    for (size_t i = 0; i < sizeof b; ++i) b[i] = Wire.read();
    s = mpu6050::decode(b);
    return true;
}

void setup() {
    Serial.begin(115200);
    Wire.begin(PIN_SDA, PIN_SCL, 400000);
    delay(200);

    while (!(writeReg(0x6B, 0x01) && writeReg(0x1A, 0x03) &&
        writeReg(0x1B, 0x08) && writeReg(0x1C, 0x00))) {
        Serial.println("MPU-6050 not found. Check wiring.");
        delay(1000);
    }

    Serial.println("Calibrating, keep the board still...");
    delay(500);
    int n = 0;
    while (n < CALIBRATION_SAMPLES) {
        Sample s;
        if (readSample(s)) {
            biasX += s.gx;
            biasY += s.gy;
            biasZ += s.gz;
            ++n;
        }
        delay(5);
    }
    biasX /= n;
    biasY /= n;
    biasZ /= n;
    Serial.println("Ready.");
}

void loop() {
    static uint32_t last = micros();
    static uint32_t lastPrintMs = 0;
    const uint32_t now = micros();
    if (now - last < PERIOD_US) return;
    const float dt = (now - last) * 1e-6f;
    last = now;

    Sample s;
    if (!readSample(s)) return;
    const tilt::Angles a = filter.update(s.ax, s.ay, s.az, s.gx - biasX,
        s.gy - biasY, s.gz - biasZ, dt);

    if (millis() - lastPrintMs >= 100) {
        lastPrintMs = millis();
        const float g = sqrtf(s.ax * s.ax + s.ay * s.ay + s.az * s.az);
        Serial.printf("roll=%7.1f  pitch=%7.1f  accel=%.2f g\n", a.roll, a.pitch, g);
    }
}