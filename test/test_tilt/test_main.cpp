#include <math.h>
#include <unity.h>
#include "tilt.h"

using namespace tilt;

void setUp() {}
void tearDown() {}

void test_wrap() {
    TEST_ASSERT_FLOAT_WITHIN(0.01f, -170.0f, wrap180(190.0f));
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 170.0f, wrap180(-190.0f));
}

void test_flat_is_zero() {
    Angles a = fromAccel(0, 0, 1);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.0f, a.roll);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.0f, a.pitch);
}

void test_accel_angles() {
    TEST_ASSERT_FLOAT_WITHIN(0.1f, 30.0f, fromAccel(0, 0.5f, 0.866f).roll);
    TEST_ASSERT_FLOAT_WITHIN(0.1f, 30.0f, fromAccel(-0.5f, 0, 0.866f).pitch);
}

void test_first_sample_starts_at_accel_angle() {
    ComplementaryFilter f(0.5f);
    Angles a = f.update(0, 0.5f, 0.866f, 0, 0, 0, 0.005f);
    TEST_ASSERT_FLOAT_WITHIN(0.1f, 30.0f, a.roll);
}

void test_gyro_is_integrated_while_accel_is_rejected() {
    ComplementaryFilter f(0.5f);
    f.update(0, 0, 1, 0, 0, 0, 0.01f);
    Angles a{0, 0};
    for (int i = 0; i < 100; ++i) a = f.update(0, 0, 2, 0, 20, 0, 0.01f);
    TEST_ASSERT_FLOAT_WITHIN(0.1f, 20.0f, a.pitch);  // 20 deg/s for 1 s
}

void test_accel_removes_gyro_drift() {
    ComplementaryFilter f(0.5f);
    Angles a{0, 0};
    for (int i = 0; i < 2000; ++i) a = f.update(0, 0, 1, 1, 1, 0, 0.005f);
    // A 1 deg/s bias settles near bias * tau, not at 10 degrees.
    TEST_ASSERT_FLOAT_WITHIN(0.05f, 0.5f, a.roll);
    TEST_ASSERT_FLOAT_WITHIN(0.05f, 0.5f, a.pitch);
}

void test_roll_wraps_the_short_way() {
    ComplementaryFilter f(0.5f);
    const float s = sinf(179.0f * 3.14159265f / 180.0f);
    const float c = cosf(179.0f * 3.14159265f / 180.0f);
    f.update(0, s, c, 0, 0, 0, 0.01f);        // +179 deg
    Angles a = f.update(0, -s, c, 0, 0, 0, 0.01f);  // -179 deg
    TEST_ASSERT_TRUE(fabsf(a.roll) > 178.0f);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_wrap);
    RUN_TEST(test_flat_is_zero);
    RUN_TEST(test_accel_angles);
    RUN_TEST(test_first_sample_starts_at_accel_angle);
    RUN_TEST(test_gyro_is_integrated_while_accel_is_rejected);
    RUN_TEST(test_accel_removes_gyro_drift);
    RUN_TEST(test_roll_wraps_the_short_way);
    return UNITY_END();
}
