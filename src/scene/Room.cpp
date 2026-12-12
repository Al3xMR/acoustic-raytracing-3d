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

void Room::generateRoomTriangles(int subdivisions) {
    int nextId = 0;
    for (int i = 0; i < NP; i++) {
        p[i].generateTriangles(subdivisions, nextId);
    }
}

double Room::maxDistance() const {
    return 10000.0;
}

Reflection Room::rayTracing(int maxReflections) {
    Reflection result(s.NRAYS, maxReflections + 1);
    r.resetEnergia();

    if (s.NRAYS <= 0 || NP <= 0 || maxReflections <= 0 || s.rays == nullptr) {
        return result;
    }

    const double soundSpeed = 343.0;
    const double timeStep = 0.002;

    for (int R = 0; R < s.NRAYS; R++) {
        Point p0 = s.p;
        Vector vi = s.rays[R].normalize();
        double totalDistance = 0.0;
        double currentEnergy = s.initialEnergy;
        int bounce = 0;

        result.points[R][0] = p0;
        result.bounceCounts[R] = 1;

        while (bounce < maxReflections) {
            double bestDist = maxDistance();
            Point bestPoint;
            Vector bestNormal;
            int hitPlane = -1;
            int hitTriangle = -1;
            int hitTriangleId = -1;

            for (int P = 0; P < NP; P++) {
                double denom = vi * p[P].n;
                if (denom < -1e-9 && p[P].NP > 0 && p[P].p != nullptr) {
                    Vector vd = p[P].p[0] - p0;
                    double d1 = (vd * p[P].n) / denom;
                    if (d1 > 1e-6 && d1 < bestDist) {
                        Point pi = p0 + vi * d1;

                        if (p[P].NT > 0 && p[P].t != nullptr) {
                            for (int T = 0; T < p[P].NT; T++) {
                                if (p[P].t[T].containsPoint(pi)) {
                                    bestDist = d1;
                                    bestPoint = pi;
                                    bestNormal = p[P].n;
                                    hitPlane = P;
                                    hitTriangle = T;
                                    hitTriangleId = p[P].t[T].id;
                                    break;
                                }
                            }
                        } else {
                            bestDist = d1;
                            bestPoint = pi;
                            bestNormal = p[P].n;
                            hitPlane = P;
                            hitTriangle = -1;
                            hitTriangleId = -1;
                        }
                    }
                }
            }

            if (hitPlane < 0) {
                break;
            }

            r.specularReception(p0, vi, bestDist, totalDistance, soundSpeed, timeStep, currentEnergy);

            totalDistance += bestDist;
            bounce++;
            result.points[R][bounce] = bestPoint;
            result.hitPlanes[R][bounce] = hitPlane;
            result.hitTriangles[R][bounce] = hitTriangle;
            result.hitTriangleIds[R][bounce] = hitTriangleId;
            result.bounceCounts[R] = bounce + 1;

            double factor = 1.0 - p[hitPlane].absorption;
            if (factor < 0.0) factor = 0.0;
            currentEnergy *= factor;

            vi = (vi - bestNormal * (2.0 * (vi * bestNormal))).normalize();
            p0 = bestPoint;
        }
    }

    return result;
}