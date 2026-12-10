#include "scene/Source.hpp"

Source::Source() : p(), rays(nullptr), NRAYS(0), initialEnergy(1.0) {}

Source::Source(const Source& other)
    : p(other.p), rays(nullptr), NRAYS(other.NRAYS), initialEnergy(other.initialEnergy) {
    if (NRAYS > 0 && other.rays != nullptr) {
        rays = new Vector[NRAYS];
        for (int i = 0; i < NRAYS; i++) {
            rays[i] = other.rays[i];
        }
    }
}

Source& Source::operator=(const Source& other) {
    if (this == &other) {
        return *this;
    }

    delete[] rays;
    rays = nullptr;
    p = other.p;
    NRAYS = other.NRAYS;
    initialEnergy = other.initialEnergy;

    if (NRAYS > 0 && other.rays != nullptr) {
        rays = new Vector[NRAYS];
        for (int i = 0; i < NRAYS; i++) {
            rays[i] = other.rays[i];
        }
    }

    return *this;
}

Source::~Source() {
    delete[] rays;
    rays = nullptr;
}

void Source::allocateRays(int count) {
    if (count <= 0) {
        return;
    }

    delete[] rays;
    NRAYS = count;
    rays = new Vector[NRAYS];
}