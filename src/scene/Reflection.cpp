#include "scene/Reflection.hpp"

Reflection::Reflection()
    : points(nullptr),
      hitPlanes(nullptr),
      hitTriangles(nullptr),
      hitTriangleIds(nullptr),
      bounceCounts(nullptr),
      nRays(0),
      maxBounces(0) {}

Reflection::Reflection(int nRays, int maxBounces)
    : points(nullptr),
      hitPlanes(nullptr),
      hitTriangles(nullptr),
      hitTriangleIds(nullptr),
      bounceCounts(nullptr),
      nRays(0),
      maxBounces(0) {
    allocate(nRays, maxBounces);
}

Reflection::Reflection(const Reflection& other)
    : points(nullptr),
      hitPlanes(nullptr),
      hitTriangles(nullptr),
      hitTriangleIds(nullptr),
      bounceCounts(nullptr),
      nRays(0),
      maxBounces(0) {
    copyFrom(other);
}

Reflection& Reflection::operator=(const Reflection& other) {
    if (this == &other) {
        return *this;
    }

    clear();
    copyFrom(other);
    return *this;
}

Reflection::~Reflection() {
    clear();
}

void Reflection::copyFrom(const Reflection& other) {
    if (other.nRays <= 0 || other.maxBounces <= 0 || other.points == nullptr) {
        return;
    }

    allocate(other.nRays, other.maxBounces);
    for (int r = 0; r < nRays; r++) {
        bounceCounts[r] = other.bounceCounts[r];
        for (int b = 0; b < maxBounces; b++) {
            points[r][b] = other.points[r][b];
            hitPlanes[r][b] = (other.hitPlanes != nullptr) ? other.hitPlanes[r][b] : -1;
            hitTriangles[r][b] = (other.hitTriangles != nullptr) ? other.hitTriangles[r][b] : -1;
            hitTriangleIds[r][b] = (other.hitTriangleIds != nullptr) ? other.hitTriangleIds[r][b] : -1;
        }
    }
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
    hitPlanes = new int*[nRays];
    hitTriangles = new int*[nRays];
    hitTriangleIds = new int*[nRays];

    for (int r = 0; r < nRays; r++) {
        bounceCounts[r] = 0;
        points[r] = new Point[maxBounces];
        hitPlanes[r] = new int[maxBounces];
        hitTriangles[r] = new int[maxBounces];
        hitTriangleIds[r] = new int[maxBounces];

        for (int b = 0; b < maxBounces; b++) {
            hitPlanes[r][b] = -1;
            hitTriangles[r][b] = -1;
            hitTriangleIds[r][b] = -1;
        }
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

    if (hitPlanes != nullptr) {
        for (int r = 0; r < nRays; r++) {
            delete[] hitPlanes[r];
        }
        delete[] hitPlanes;
        hitPlanes = nullptr;
    }

    if (hitTriangles != nullptr) {
        for (int r = 0; r < nRays; r++) {
            delete[] hitTriangles[r];
        }
        delete[] hitTriangles;
        hitTriangles = nullptr;
    }

    if (hitTriangleIds != nullptr) {
        for (int r = 0; r < nRays; r++) {
            delete[] hitTriangleIds[r];
        }
        delete[] hitTriangleIds;
        hitTriangleIds = nullptr;
    }

    delete[] bounceCounts;
    bounceCounts = nullptr;
    nRays = 0;
    maxBounces = 0;
}