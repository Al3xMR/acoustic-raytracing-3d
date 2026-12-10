#pragma once

#include "math/Point.hpp"
#include "math/Vector.hpp"

class Receptor {
public:
    double receptionRadius;
    Point c;
    double* eR;
    int iT;

    Receptor();
    Receptor(const Receptor& other);
    Receptor& operator=(const Receptor& other);
    ~Receptor();

    void iniEnergia(int n);
    void specularReception(const Point& p, const Vector& v, int tV, double energy = 1.0);
};