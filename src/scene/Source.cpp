#include "scene/Source.hpp"
#include <cmath>
#include <vector>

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

void Source::generateSphericalFaces(int faceCount) {
    if (faceCount < 12) {
        faceCount = 12;
    }

    allocateRays(faceCount);

    // Malla geodésica base (icosaedro de 20 caras triangulares)
    const double t = (1.0 + std::sqrt(5.0)) / 2.0;
    std::vector<Vector> verts = {
        Vector(-1,  t,  0).normalize(), Vector( 1,  t,  0).normalize(),
        Vector(-1, -t,  0).normalize(), Vector( 1, -t,  0).normalize(),
        Vector( 0, -1,  t).normalize(), Vector( 0,  1,  t).normalize(),
        Vector( 0, -1, -t).normalize(), Vector( 0,  1, -t).normalize(),
        Vector( t,  0, -1).normalize(), Vector( t,  0,  1).normalize(),
        Vector(-t,  0, -1).normalize(), Vector(-t,  0,  1).normalize()
    };

    struct Tri { int a, b, c; };
    std::vector<Tri> faces = {
        {0, 11, 5}, {0, 5, 1}, {0, 1, 7}, {0, 7, 10}, {0, 10, 11},
        {1, 5, 9}, {5, 11, 4}, {11, 10, 2}, {10, 7, 6}, {7, 1, 8},
        {3, 9, 4}, {3, 4, 2}, {3, 2, 6}, {3, 6, 8}, {3, 8, 9},
        {4, 9, 5}, {2, 4, 11}, {6, 2, 10}, {8, 6, 7}, {9, 8, 1}
    };

    // Subdividir caras hasta cubrir al menos faceCount
    while (static_cast<int>(faces.size()) < faceCount) {
        std::vector<Tri> nextFaces;
        nextFaces.reserve(faces.size() * 4);
        for (const auto& f : faces) {
            Vector ab = ((verts[f.a] + verts[f.b]) * 0.5).normalize();
            Vector bc = ((verts[f.b] + verts[f.c]) * 0.5).normalize();
            Vector ca = ((verts[f.c] + verts[f.a]) * 0.5).normalize();

            int iab = static_cast<int>(verts.size()); verts.push_back(ab);
            int ibc = static_cast<int>(verts.size()); verts.push_back(bc);
            int ica = static_cast<int>(verts.size()); verts.push_back(ca);

            nextFaces.push_back({f.a, iab, ica});
            nextFaces.push_back({f.b, ibc, iab});
            nextFaces.push_back({f.c, ica, ibc});
            nextFaces.push_back({iab, ibc, ica});
        }
        faces = std::move(nextFaces);
    }

    // Si faceCount coincide con una subdivisión exacta (20, 80, 320...), usar centroides de cara
    if (static_cast<int>(faces.size()) == faceCount) {
        for (int i = 0; i < faceCount; i++) {
            Vector centroid = verts[faces[i].a] + verts[faces[i].b] + verts[faces[i].c];
            rays[i] = centroid.normalize();
        }
        return;
    }

    // Para cualquier otro número exacto (ej. 12, 32, 50, 100), distribución uniforme de Fibonacci
    const double goldenAngle = 3.14159265358979323846 * (3.0 - std::sqrt(5.0));
    for (int i = 0; i < faceCount; i++) {
        double y = 1.0 - (2.0 * i + 1.0) / static_cast<double>(faceCount);
        double radius = std::sqrt(1.0 - y * y);
        double theta = goldenAngle * i;
        rays[i] = Vector(std::cos(theta) * radius, y, std::sin(theta) * radius).normalize();
    }
}