#include "scene/Room.hpp"
#include <cmath>

Room::Room() : p(nullptr), NP(0), s(), r() {}

Room::Room(const Room& other) : p(nullptr), NP(other.NP), s(other.s), r(other.r) {
    if (NP > 0 && other.p != nullptr) {
        p = new Plane[NP];
        for (int i = 0; i < NP; i++) {
            p[i] = other.p[i];
        }
    }
}

Room& Room::operator=(const Room& other) {
    if (this == &other) {
        return *this;
    }

    delete[] p;
    p = nullptr;
    NP = other.NP;
    s = other.s;
    r = other.r;

    if (NP > 0 && other.p != nullptr) {
        p = new Plane[NP];
        for (int i = 0; i < NP; i++) {
            p[i] = other.p[i];
        }
    }

    return *this;
}

Room::~Room() {
    delete[] p;
    p = nullptr;
}

void Room::allocatePlanes(int count) {
    if (count <= 0) {
        return;
    }

    delete[] p;
    NP = count;
    p = new Plane[NP];
}

double Room::maxDistance() const {
    return 10000.0;
}

Reflection Room::rayTracing(int maxReflections) {
    Reflection result(s.NRAYS, maxReflections + 1);
    if (s.NRAYS <= 0 || NP <= 0 || maxReflections <= 0) {
        return result;
    }

    const double soundSpeed = 343.0;
    const double timeStep = 0.001;

    for (int R = 0; R < s.NRAYS; R++) {
        Point p0 = s.p;
        Vector vi = s.rays[R].normalize();
        double totalDistance = 0.0;
        int bounce = 0;

        result.points[R][0] = p0;
        result.bounceCounts[R] = 1;

        while (bounce < maxReflections) {
            double d0 = maxDistance();
            Point pi;
            Vector ni;
            bool hit = false;

            for (int P = 0; P < NP; P++) {
                double denom = vi * p[P].n;
                if (denom < -1e-9 && p[P].NP > 0) {
                    Vector vd = p[P].p[0] - p0;
                    double d1 = (vd * p[P].n) / denom;
                    if (d1 > 1e-6 && d1 < d0) {
                        d0 = d1;
                        pi = p0 + vi * d1;
                        ni = p[P].n;
                        hit = true;
                    }
                }
            }

            if (!hit) {
                break;
            }

            int tV = static_cast<int>((totalDistance / soundSpeed) / timeStep);
            r.specularReception(p0, vi, tV, s.initialEnergy);

            totalDistance += d0;
            bounce++;
            result.points[R][bounce] = pi;
            result.bounceCounts[R] = bounce + 1;

            vi = (vi - ni * (2.0 * (vi * ni))).normalize();
            p0 = pi;
        }
    }

    return result;
}