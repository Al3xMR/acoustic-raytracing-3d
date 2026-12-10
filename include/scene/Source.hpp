#pragma once

#include "math/Point.hpp"
#include "math/Vector.hpp"

class Source {
public:
    Point p;
    Vector* rays;
    int NRAYS;
    double initialEnergy;

    Source();
    Source(const Source& other);
    Source& operator=(const Source& other);
    ~Source();

    void allocateRays(int count);
    void generateSphericalFaces(int faceCount);
};