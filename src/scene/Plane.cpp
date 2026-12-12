#include "scene/Plane.hpp"
#include <vector>

Plane::Plane() : p(nullptr), NP(0), t(nullptr), NT(0), n(), absorption(0.15) {}

Plane::Plane(const Plane& other) : p(nullptr), NP(0), t(nullptr), NT(0), n(), absorption(0.15) {
    copyFrom(other);
}

Plane& Plane::operator=(const Plane& other) {
    if (this == &other) {
        return *this;
    }
    release();
    copyFrom(other);
    return *this;
}

Plane::~Plane() {
    release();
}

void Plane::release() {
    delete[] p;
    p = nullptr;
    NP = 0;

    delete[] t;
    t = nullptr;
    NT = 0;
}

void Plane::copyFrom(const Plane& other) {
    NP = other.NP;
    NT = other.NT;
    n = other.n;
    absorption = other.absorption;

    if (NP > 0 && other.p != nullptr) {
        p = new Point[NP];
        for (int i = 0; i < NP; i++) {
            p[i] = other.p[i];
        }
    }

    if (NT > 0 && other.t != nullptr) {
        t = new Triangle[NT];
        for (int i = 0; i < NT; i++) {
            t[i] = other.t[i];
        }
    }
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

void Plane::clearTriangles() {
    delete[] t;
    t = nullptr;
    NT = 0;
}

void Plane::generateTriangles(int subdivisions, int& nextTriangleId) {
    clearTriangles();

    if (NP < 3 || p == nullptr) {
        return;
    }

    if (subdivisions < 1) {
        subdivisions = 1;
    }

    if (NP == 4) {
        Vector v1 = p[1] - p[0];
        Vector v2 = p[2] - p[1];
        double len1 = v1.magnitude();
        double len2 = v2.magnitude();

        if (len1 <= 1e-9 || len2 <= 1e-9) {
            return;
        }

        Vector dir1 = v1.normalize();
        Vector dir2 = v2.normalize();
        double step1 = len1 / static_cast<double>(subdivisions);
        double step2 = len2 / static_cast<double>(subdivisions);

        int gridSize = subdivisions + 1;
        std::vector<std::vector<Point>> grid(gridSize, std::vector<Point>(gridSize));

        for (int i = 0; i <= subdivisions; i++) {
            grid[i][0] = p[0] + dir1 * (step1 * i);
            for (int j = 1; j <= subdivisions; j++) {
                grid[i][j] = grid[i][0] + dir2 * (step2 * j);
            }
        }

        NT = 2 * subdivisions * subdivisions;
        t = new Triangle[NT];
        int idx = 0;

        for (int i = 0; i < subdivisions; i++) {
            for (int j = 0; j < subdivisions; j++) {
                const Point& c00 = grid[i][j];
                const Point& c10 = grid[i + 1][j];
                const Point& c11 = grid[i + 1][j + 1];
                const Point& c01 = grid[i][j + 1];

                t[idx].p0 = c00;
                t[idx].p1 = c10;
                t[idx].p2 = c11;
                t[idx].id = nextTriangleId++;
                t[idx].computeCentroid();
                t[idx].computeProjection();
                idx++;

                t[idx].p0 = c00;
                t[idx].p1 = c11;
                t[idx].p2 = c01;
                t[idx].id = nextTriangleId++;
                t[idx].computeCentroid();
                t[idx].computeProjection();
                idx++;
            }
        }
        return;
    }

    NT = NP - 2;
    t = new Triangle[NT];
    for (int k = 0; k < NT; k++) {
        t[k].p0 = p[0];
        t[k].p1 = p[k + 1];
        t[k].p2 = p[k + 2];
        t[k].id = nextTriangleId++;
        t[k].computeCentroid();
        t[k].computeProjection();
    }
}

void Plane::calculateNormal() {
    if (NP < 3) {
        return;
    }

    Vector v1 = p[1] - p[0];
    Vector v2 = (NP >= 4) ? (p[3] - p[0]) : (p[2] - p[0]);
    n = (v1 / v2).normalize();
}