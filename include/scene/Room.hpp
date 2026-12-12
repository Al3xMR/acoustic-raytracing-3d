#pragma once

#include "scene/Plane.hpp"
#include "scene/Receptor.hpp"
#include "scene/Reflection.hpp"
#include "scene/Source.hpp"

class Room {
public:
    Plane* p;
    int NP;
    Source s;
    Receptor r;

    Room();
    Room(const Room& other);
    Room& operator=(const Room& other);
    ~Room();

    void allocatePlanes(int count);
    void generateRoomTriangles(int subdivisions);
    double maxDistance() const;
    Reflection rayTracing(int maxReflections);
};