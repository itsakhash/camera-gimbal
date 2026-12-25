#include "tilt.h"
#include <math.h>

namespace tilt {

namespace {
constexpr float DEG_PER_RAD = 57.2957795f;
constexpr float ACCEL_TOLERANCE_G = 0.15f;  // ignore accel when being shaken
constexpr float MAX_PITCH_FOR_RATES = 80.0f;  // tan() blows up near 90
}

float wrap180(float deg) {
    deg = fmodf(deg + 180.0f, 360.0f);
    if (deg < 0.0f) deg += 360.0f;
    return deg - 180.0f;
}

Angles fromAccel(float ax, float ay, float az) {
    Angles a;
    a.roll = atan2f(ay, az) * DEG_PER_RAD;
    a.pitch = atan2f(-ax, sqrtf(ay * ay + az * az)) * DEG_PER_RAD;
    return a;
}

Angles ComplementaryFilter::update(float ax, float ay, float az,
                                   float gx, float gy, float gz, float dt) {
    const float magnitude = sqrtf(ax * ax + ay * ay + az * az);
    const bool accelOk = fabsf(magnitude - 1.0f) <= ACCEL_TOLERANCE_G;

    if (!started_) {
        if (accelOk) {
            angle_ = fromAccel(ax, ay, az);
            started_ = true;
        }
        return angle_;
    }

    // Convert body rates to roll and pitch rates.
    float p = angle_.pitch;
    if (p > MAX_PITCH_FOR_RATES) p = MAX_PITCH_FOR_RATES;
    if (p < -MAX_PITCH_FOR_RATES) p = -MAX_PITCH_FOR_RATES;
    const float sr = sinf(angle_.roll / DEG_PER_RAD);
    const float cr = cosf(angle_.roll / DEG_PER_RAD);
    const float tp = tanf(p / DEG_PER_RAD);
    const float rollRate = gx + (sr * gy + cr * gz) * tp;
    const float pitchRate = cr * gy - sr * gz;

    float roll = angle_.roll + rollRate * dt;
    float pitch = angle_.pitch + pitchRate * dt;

    if (accelOk) {
        const Angles acc = fromAccel(ax, ay, az);
        const float k = dt / (tau_ + dt);
        roll += k * wrap180(acc.roll - roll);
        pitch += k * (acc.pitch - pitch);
    }

    angle_.roll = wrap180(roll);
    angle_.pitch = pitch;
    return angle_;
}

}  // namespace tilt
