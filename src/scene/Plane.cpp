#include "scene/Plane.hpp"

Plane::Plane() : p(nullptr), NP(0), n(), absorption(0.15) {}

Plane::Plane(const Plane& other)
    : p(nullptr), NP(other.NP), n(other.n), absorption(other.absorption) {
    if (NP > 0 && other.p != nullptr) {
        p = new Point[NP];
        for (int i = 0; i < NP; i++) {
            p[i] = other.p[i];
        }
    }
}

Plane& Plane::operator=(const Plane& other) {
    if (this == &other) {
        return *this;
    }

    delete[] p;
    p = nullptr;
    NP = other.NP;
    n = other.n;
    absorption = other.absorption;

    if (NP > 0 && other.p != nullptr) {
        p = new Point[NP];
        for (int i = 0; i < NP; i++) {
            p[i] = other.p[i];
        }
    }

    return *this;
}

Plane::~Plane() {
    delete[] p;
    p = nullptr;
}

void Plane::addPoint(int N) {
    if (N <= 0) {
        return;
    }

    Point* tp = new Point[N + NP];
    for (int i = 0; i < NP; i++) {
        tp[i] = p[i];
    }
    for (int i = NP; i < N + NP; i++) {
        tp[i].init();
    }

    delete[] p;
    p = tp;
    NP += N;
}

void Plane::calculateNormal() {
    if (NP < 3) {
        return;
    }

    Vector v1 = p[1] - p[0];
    Vector v2 = (NP >= 4) ? (p[3] - p[0]) : (p[2] - p[0]);
    n = (v1 / v2).normalize();
}