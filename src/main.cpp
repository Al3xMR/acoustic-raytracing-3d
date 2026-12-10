#include <iostream>
#include "scene/Room.hpp"

static void buildCubeRoom(Room& room) {
    room.allocatePlanes(6);

    // Piso (y = -2), normal hacia +Y
    room.p[0].addPoint(4);
    room.p[0].p[0] = Point(-2.0, -2.0, -2.0);
    room.p[0].p[1] = Point( 2.0, -2.0, -2.0);
    room.p[0].p[2] = Point( 2.0, -2.0,  2.0);
    room.p[0].p[3] = Point(-2.0, -2.0,  2.0);
    room.p[0].n = Vector(0.0, 1.0, 0.0);

    // Techo (y = 2), normal hacia -Y
    room.p[1].addPoint(4);
    room.p[1].p[0] = Point(-2.0, 2.0, -2.0);
    room.p[1].p[1] = Point( 2.0, 2.0, -2.0);
    room.p[1].p[2] = Point( 2.0, 2.0,  2.0);
    room.p[1].p[3] = Point(-2.0, 2.0,  2.0);
    room.p[1].n = Vector(0.0, -1.0, 0.0);

    // Pared izquierda (x = -2), normal hacia +X
    room.p[2].addPoint(4);
    room.p[2].p[0] = Point(-2.0, -2.0, -2.0);
    room.p[2].p[1] = Point(-2.0,  2.0, -2.0);
    room.p[2].p[2] = Point(-2.0,  2.0,  2.0);
    room.p[2].p[3] = Point(-2.0, -2.0,  2.0);
    room.p[2].n = Vector(1.0, 0.0, 0.0);

    // Pared derecha (x = 2), normal hacia -X
    room.p[3].addPoint(4);
    room.p[3].p[0] = Point(2.0, -2.0, -2.0);
    room.p[3].p[1] = Point(2.0,  2.0, -2.0);
    room.p[3].p[2] = Point(2.0,  2.0,  2.0);
    room.p[3].p[3] = Point(2.0, -2.0,  2.0);
    room.p[3].n = Vector(-1.0, 0.0, 0.0);

    // Pared trasera (z = -2), normal hacia +Z
    room.p[4].addPoint(4);
    room.p[4].p[0] = Point(-2.0, -2.0, -2.0);
    room.p[4].p[1] = Point( 2.0, -2.0, -2.0);
    room.p[4].p[2] = Point( 2.0,  2.0, -2.0);
    room.p[4].p[3] = Point(-2.0,  2.0, -2.0);
    room.p[4].n = Vector(0.0, 0.0, 1.0);

    // Pared frontal (z = 2), normal hacia -Z
    room.p[5].addPoint(4);
    room.p[5].p[0] = Point(-2.0, -2.0, 2.0);
    room.p[5].p[1] = Point( 2.0, -2.0, 2.0);
    room.p[5].p[2] = Point( 2.0,  2.0, 2.0);
    room.p[5].p[3] = Point(-2.0,  2.0, 2.0);
    room.p[5].n = Vector(0.0, 0.0, -1.0);
}

int main() {
    Room room;
    buildCubeRoom(room);

    room.s.p = Point(0.0, 0.0, 0.0);
    room.s.allocateRays(2);
    room.s.rays[0] = Vector(1.0, 0.5, 0.2);
    room.s.rays[1] = Vector(-0.5, -1.0, 0.3);

    room.r.c = Point(1.0, 0.0, 0.0);
    room.r.iniEnergia(100);

    Reflection reflections = room.rayTracing(4);

    for (int r = 0; r < reflections.nRays; r++) {
        std::cout << "Rayo " << r << ":\n";
        for (int b = 0; b < reflections.bounceCounts[r]; b++) {
            const Point& pt = reflections.points[r][b];
            std::cout << "  [" << b << "] (" << pt.x << ", " << pt.y << ", " << pt.z << ")\n";
        }
    }

    return 0;
}