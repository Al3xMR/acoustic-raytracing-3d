#pragma once

#include "math/Point.hpp"
#include "math/Vector.hpp"
#include "scene/Triangle.hpp"

class Plane {
public:
    Point* p;
    int NP;
    Triangle* t;
    int NT;
    Vector n;
    double absorption;

    Plane();
    Plane(const Plane& other);
    Plane& operator=(const Plane& other);
    ~Plane();

    void addPoint(int N);
    void clearTriangles();
    void generateTriangles(int subdivisions, int& nextTriangleId);
    void calculateNormal();

private:
    void copyFrom(const Plane& other);
    void release();
};