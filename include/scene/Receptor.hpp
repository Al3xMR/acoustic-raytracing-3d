#pragma once

#include "math/Point.hpp"
#include "math/Vector.hpp"


class Receptor {
public:
    double receptionRadius;
    Point c;
    double* eR;
    int* hitBins;
    int iT;
    int hitCount;

    Receptor();
    Receptor(const Receptor& other);
    Receptor& operator=(const Receptor& other);
    ~Receptor();

    void iniEnergia(int n);
    void resetEnergia();
    double specularReception(const Point& p, const Vector& v, double segLen, double baseDistance, double soundSpeed, double timeStep, double energy);
};