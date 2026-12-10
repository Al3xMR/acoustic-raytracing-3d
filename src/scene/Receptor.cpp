#include "scene/Receptor.hpp"
#include <cmath>

Receptor::Receptor() : receptionRadius(0.3), c(), eR(nullptr), iT(0) {}

Receptor::Receptor(const Receptor& other)
    : receptionRadius(other.receptionRadius), c(other.c), eR(nullptr), iT(other.iT) {
    if (iT > 0 && other.eR != nullptr) {
        eR = new double[iT];
        for (int i = 0; i < iT; i++) {
            eR[i] = other.eR[i];
        }
    }
}

Receptor& Receptor::operator=(const Receptor& other) {
    if (this == &other) {
        return *this;
    }

    delete[] eR;
    eR = nullptr;
    receptionRadius = other.receptionRadius;
    c = other.c;
    iT = other.iT;

    if (iT > 0 && other.eR != nullptr) {
        eR = new double[iT];
        for (int i = 0; i < iT; i++) {
            eR[i] = other.eR[i];
        }
    }

    return *this;
}

Receptor::~Receptor() {
    delete[] eR;
    eR = nullptr;
}

void Receptor::iniEnergia(int n) {
    if (iT == 0 && n > 0) {
        iT = n;
        eR = new double[iT];
        for (int i = 0; i < iT; i++) {
            eR[i] = 0.0;
        }
    }
}

void Receptor::specularReception(const Point& p, const Vector& v, int tV, double energy) {
    if (eR == nullptr || tV < 0 || tV >= iT) {
        return;
    }

    Vector dir = v.normalize();
    Vector oc = c - p;
    double proj = oc * dir;
    if (proj < 0.0) {
        return;
    }

    Point closest = p + dir * proj;
    double dist = (c - closest).magnitude();

    if (dist <= receptionRadius) {
        eR[tV] += energy;
    }
}