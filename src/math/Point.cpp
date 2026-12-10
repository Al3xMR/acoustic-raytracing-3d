#include "math/Point.hpp"

Point::Point() : x(0.0), y(0.0), z(0.0) {}

Point::Point(double x, double y, double z) : x(x), y(y), z(z) {}

void Point::init() {
    x = 0.0;
    y = 0.0;
    z = 0.0;
}

Vector Point::operator-(const Point& p) const {
    return Vector(x - p.x, y - p.y, z - p.z);
}

Point Point::operator+(const Vector& v) const {
    return Point(x + v.x, y + v.y, z + v.z);
}

Point Point::operator-(const Vector& v) const {
    return Point(x - v.x, y - v.y, z - v.z);
}