#pragma once

#include "math/Point.hpp"
#include "math/Vector.hpp"

class Plane {
public:
    Point* p;
    int NP;
    Vector n;

    Plane();
    Plane(const Plane& other);
    Plane& operator=(const Plane& other);
    ~Plane();

    void addPoint(int N);
    void calculateNormal();
};