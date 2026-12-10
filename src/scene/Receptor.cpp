#include "scene/Receptor.hpp"
#include <cmath>

Receptor::Receptor()
    : receptionRadius(0.3), c(), eR(nullptr), hitBins(nullptr), iT(0), hitCount(0) {}

Receptor::Receptor(const Receptor& other)
    : receptionRadius(other.receptionRadius),
      c(other.c),
      eR(nullptr),
      hitBins(nullptr),
      iT(other.iT),
      hitCount(other.hitCount) {
    if (iT > 0 && other.eR != nullptr) {
        eR = new double[iT];
        hitBins = new int[iT];
        for (int i = 0; i < iT; i++) {
            eR[i] = other.eR[i];
            hitBins[i] = (other.hitBins != nullptr) ? other.hitBins[i] : 0;
        }
    }
}

Receptor& Receptor::operator=(const Receptor& other) {
    if (this == &other) {
        return *this;
    }

    delete[] eR;
    delete[] hitBins;
    eR = nullptr;
    hitBins = nullptr;

    receptionRadius = other.receptionRadius;
    c = other.c;
    iT = other.iT;
    hitCount = other.hitCount;

    if (iT > 0 && other.eR != nullptr) {
        eR = new double[iT];
        hitBins = new int[iT];
        for (int i = 0; i < iT; i++) {
            eR[i] = other.eR[i];
            hitBins[i] = (other.hitBins != nullptr) ? other.hitBins[i] : 0;
        }
    }

    return *this;
}

Receptor::~Receptor() {
    delete[] eR;
    delete[] hitBins;
    eR = nullptr;
    hitBins = nullptr;
}

void Receptor::iniEnergia(int n) {
    if (n <= 0) return;
    if (iT != n) {
        delete[] eR;
        delete[] hitBins;
        iT = n;
        eR = new double[iT];
        hitBins = new int[iT];
    }
    resetEnergia();
}

void Receptor::resetEnergia() {
    hitCount = 0;
    if (eR == nullptr) return;
    for (int i = 0; i < iT; i++) {
        eR[i] = 0.0;
        if (hitBins != nullptr) {
            hitBins[i] = 0;
        }
    }
}

double Receptor::specularReception(const Point& p, const Vector& v, double segLen, double baseDistance, double soundSpeed, double timeStep, double energy) {
    if (eR == nullptr || segLen <= 1e-9) {
        return -1.0;
    }

    Vector dir = v.normalize();
    Vector oc = c - p;
    double proj = oc * dir;

    if (proj < 0.0 || proj > segLen) {
        return -1.0;
    }

    Point closest = p + dir * proj;
    double distToCenter = (c - closest).magnitude();

    if (distToCenter <= receptionRadius) {
        hitCount++;
        double arrivalDist = baseDistance + proj;
        int tV = static_cast<int>((arrivalDist / soundSpeed) / timeStep);
        if (tV >= 0 && tV < iT) {
            eR[tV] += energy;
            if (hitBins != nullptr) {
                hitBins[tV]++;
            }
        }
        return arrivalDist;
    }

    return -1.0;
}