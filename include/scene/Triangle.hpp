#pragma once

#include "math/Point.hpp"
#include "math/Vector.hpp"

enum class TriangleProjection {
    None = -1,
    XY = 0,
    XZ = 1,
    YZ = 2
};

class Triangle {
public:
    Point p0;
    Point p1;
    Point p2;
    Point centroid;
    int id;
    double a0;
    TriangleProjection projection;

    Triangle();

    void computeCentroid();
    double area() const;
    void computeProjection();
    bool containsPoint(const Point& pt) const;
};