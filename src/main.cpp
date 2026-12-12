#include <iostream>
#include "render/Renderer.hpp"
#include "scene/Room.hpp"

static void buildCubeRoom(Room& room, double materialAbsorption, int subdivisions) {
    room.allocatePlanes(6);

    for (int i = 0; i < 6; i++) {
        room.p[i].addPoint(4);
        room.p[i].absorption = materialAbsorption;
    }

    room.p[0].p[0] = Point(-2.0, -2.0, -2.0);
    room.p[0].p[1] = Point( 2.0, -2.0, -2.0);
    room.p[0].p[2] = Point( 2.0, -2.0,  2.0);
    room.p[0].p[3] = Point(-2.0, -2.0,  2.0);
    room.p[0].n = Vector(0.0, 1.0, 0.0);

    room.p[1].p[0] = Point(-2.0, 2.0, -2.0);
    room.p[1].p[1] = Point( 2.0, 2.0, -2.0);
    room.p[1].p[2] = Point( 2.0, 2.0,  2.0);
    room.p[1].p[3] = Point(-2.0, 2.0,  2.0);
    room.p[1].n = Vector(0.0, -1.0, 0.0);

    room.p[2].p[0] = Point(-2.0, -2.0, -2.0);
    room.p[2].p[1] = Point(-2.0,  2.0, -2.0);
    room.p[2].p[2] = Point(-2.0,  2.0,  2.0);
    room.p[2].p[3] = Point(-2.0, -2.0,  2.0);
    room.p[2].n = Vector(1.0, 0.0, 0.0);

    room.p[3].p[0] = Point(2.0, -2.0, -2.0);
    room.p[3].p[1] = Point(2.0,  2.0, -2.0);
    room.p[3].p[2] = Point(2.0,  2.0,  2.0);
    room.p[3].p[3] = Point(2.0, -2.0,  2.0);
    room.p[3].n = Vector(-1.0, 0.0, 0.0);

    room.p[4].p[0] = Point(-2.0, -2.0, -2.0);
    room.p[4].p[1] = Point( 2.0, -2.0, -2.0);
    room.p[4].p[2] = Point( 2.0,  2.0, -2.0);
    room.p[4].p[3] = Point(-2.0,  2.0, -2.0);
    room.p[4].n = Vector(0.0, 0.0, 1.0);

    room.p[5].p[0] = Point(-2.0, -2.0, 2.0);
    room.p[5].p[1] = Point( 2.0, -2.0, 2.0);
    room.p[5].p[2] = Point( 2.0,  2.0, 2.0);
    room.p[5].p[3] = Point(-2.0,  2.0, 2.0);
    room.p[5].n = Vector(0.0, 0.0, -1.0);

    room.generateRoomTriangles(subdivisions);
}

int main() {
    Room room;
    const int subdivisions = 4;
    buildCubeRoom(room, 0.15, subdivisions);

    room.s.p = Point(1.5, 0.0, 1.0);

    room.r.c = Point(-1.5, 0.0, -1.0);
    room.r.receptionRadius = 0.3;
    room.r.iniEnergia(200);

    Renderer renderer(1100, 800, "Propagacion Omnidireccional 3D");
    if (!renderer.init()) {
        return -1;
    }

    renderer.bindSimulation(&room, 5);
    renderer.run();

    return 0;
}