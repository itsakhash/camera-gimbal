// Hardware-free tilt estimation, so it can be tested on the PC.
#pragma once

namespace tilt {

struct Angles {
    float roll;   // deg, about the sensor X axis
    float pitch;  // deg, about the sensor Y axis
};

// Wraps an angle into [-180, 180).
float wrap180(float deg);

// Tilt from gravity alone. Any unit works for the accelerations.
Angles fromAccel(float ax, float ay, float az);

// Blends the gyro (smooth, but drifts) with the accelerometer (noisy, no drift).
class ComplementaryFilter {
public:
    // tauSeconds: how slowly the accelerometer corrects the gyro.
    explicit ComplementaryFilter(float tauSeconds) : tau_(tauSeconds) {}

    // Accelerations in g, rates in deg/s, dt in seconds.
    Angles update(float ax, float ay, float az,
                  float gx, float gy, float gz, float dt);

private:
    float tau_;
    Angles angle_{0.0f, 0.0f};
    bool started_ = false;
};

}  // namespace tilt
