#pragma once

struct Vector3D
{
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;

    constexpr Vector3D(double x_val = 0.0, double y_val = 0.0, double z_val = 0.0)
        : x(x_val), y(y_val), z(z_val) {}
};