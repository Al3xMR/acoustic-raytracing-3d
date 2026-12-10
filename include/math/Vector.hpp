#pragma once

class Vector {
public:
    double x;
    double y;
    double z;

    Vector();
    Vector(double x, double y, double z);

    Vector operator+(const Vector& v) const;
    Vector operator-(const Vector& v) const;
    Vector operator*(double scalar) const;
    double operator*(const Vector& v) const;
    Vector operator/(const Vector& v) const;

    double magnitude() const;
    Vector normalize() const;
};