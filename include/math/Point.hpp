#pragma once

#include "math/Vector.hpp"

class Point {
public:
    double x;
    double y;
    double z;

    Point();
    Point(double x, double y, double z);

    void init();

    Vector operator-(const Point& p) const;
    Point operator+(const Vector& v) const;
    Point operator-(const Vector& v) const;
};