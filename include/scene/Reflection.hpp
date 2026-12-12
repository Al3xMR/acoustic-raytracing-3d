#pragma once

#include "math/Point.hpp"

class Reflection {
public:
    Point** points;
    int** hitPlanes;
    int** hitTriangles;
    int** hitTriangleIds;
    int* bounceCounts;
    int nRays;
    int maxBounces;

    Reflection();
    Reflection(int nRays, int maxBounces);
    Reflection(const Reflection& other);
    Reflection& operator=(const Reflection& other);
    ~Reflection();

    void allocate(int rays, int bounces);
    void clear();

private:
    void copyFrom(const Reflection& other);
};