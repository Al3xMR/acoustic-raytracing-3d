#include "scene/Reflection.hpp"

Reflection::Reflection() : points(nullptr), bounceCounts(nullptr), nRays(0), maxBounces(0) {}

Reflection::Reflection(int nRays, int maxBounces)
    : points(nullptr), bounceCounts(nullptr), nRays(0), maxBounces(0) {
    allocate(nRays, maxBounces);
}

Reflection::Reflection(const Reflection& other)
    : points(nullptr), bounceCounts(nullptr), nRays(0), maxBounces(0) {
    if (other.nRays > 0 && other.maxBounces > 0 && other.points != nullptr) {
        allocate(other.nRays, other.maxBounces);
        for (int r = 0; r < nRays; r++) {
            bounceCounts[r] = other.bounceCounts[r];
            for (int b = 0; b < maxBounces; b++) {
                points[r][b] = other.points[r][b];
            }
        }
    }
}

Reflection& Reflection::operator=(const Reflection& other) {
    if (this == &other) {
        return *this;
    }

    clear();
    if (other.nRays > 0 && other.maxBounces > 0 && other.points != nullptr) {
        allocate(other.nRays, other.maxBounces);
        for (int r = 0; r < nRays; r++) {
            bounceCounts[r] = other.bounceCounts[r];
            for (int b = 0; b < maxBounces; b++) {
                points[r][b] = other.points[r][b];
            }
        }
    }

    return *this;
}

Reflection::~Reflection() {
    clear();
}

void Reflection::allocate(int rays, int bounces) {
    clear();
    if (rays <= 0 || bounces <= 0) {
        return;
    }

    nRays = rays;
    maxBounces = bounces;
    bounceCounts = new int[nRays];
    points = new Point*[nRays];

    for (int r = 0; r < nRays; r++) {
        bounceCounts[r] = 0;
        points[r] = new Point[maxBounces];
    }
}

void Reflection::clear() {
    if (points != nullptr) {
        for (int r = 0; r < nRays; r++) {
            delete[] points[r];
        }
        delete[] points;
        points = nullptr;
    }

    delete[] bounceCounts;
    bounceCounts = nullptr;
    nRays = 0;
    maxBounces = 0;
}