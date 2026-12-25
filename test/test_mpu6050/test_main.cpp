#include <unity.h>
#include "mpu6050.h"

void setUp() {}
void tearDown() {}

void test_one_g_and_negative_values() {
    // ax = +1 g, ay = -1 g, az = +0.5 g
    const uint8_t b[14] = {0x40, 0x00, 0xC0, 0x00, 0x20, 0x00, 0, 0, 0, 0, 0, 0, 0, 0};
    const mpu6050::Sample s = mpu6050::decode(b);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 1.0f, s.ax);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, -1.0f, s.ay);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.5f, s.az);
}

void test_gyro_skips_temperature() {
    // temperature bytes are junk; gx = 655, gy = -655, gz = 131 counts
    const uint8_t b[14] = {0, 0, 0, 0, 0, 0, 0x7F, 0xFF, 0x02, 0x8F, 0xFD, 0x71, 0x00, 0x83};
    const mpu6050::Sample s = mpu6050::decode(b);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 10.0f, s.gx);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, -10.0f, s.gy);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 2.0f, s.gz);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_one_g_and_negative_values);
    RUN_TEST(test_gyro_skips_temperature);
    return UNITY_END();
}
