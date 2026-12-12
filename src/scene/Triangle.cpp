#include "scene/Triangle.hpp"
#include <cmath>

Triangle::Triangle()
    : p0(), p1(), p2(), centroid(), id(-1), a0(0.0), projection(TriangleProjection::None) {}

void Triangle::computeCentroid() {
    centroid = Point(
        (p0.x + p1.x + p2.x) / 3.0,
        (p0.y + p1.y + p2.y) / 3.0,
        (p0.z + p1.z + p2.z) / 3.0
    );
}

double Triangle::area() const {
    Vector cross = (p1 - p0) / (p2 - p0);
    return 0.5 * cross.magnitude();
}

void Triangle::computeProjection() {
    Vector cross = (p1 - p0) / (p2 - p0);
    double nx2 = cross.x * cross.x;
    double ny2 = cross.y * cross.y;
    double nz2 = cross.z * cross.z;

    const double eps = 1e-9;
    if (nx2 >= ny2 && nx2 >= nz2) {
        projection = TriangleProjection::YZ;
        double denom = -p1.y * p0.z + p2.y * p0.z + p0.y * p1.z - p2.y * p1.z - p0.y * p2.z + p1.y * p2.z;
        a0 = (std::fabs(denom) > eps) ? (1.0 / denom) : 0.0;
    } else if (ny2 >= nx2 && ny2 >= nz2) {
        projection = TriangleProjection::XZ;
        double denom = -p1.x * p0.z + p2.x * p0.z + p0.x * p1.z - p2.x * p1.z - p0.x * p2.z + p1.x * p2.z;
        a0 = (std::fabs(denom) > eps) ? (1.0 / denom) : 0.0;
    } else {
        projection = TriangleProjection::XY;
        double denom = -p1.x * p0.y + p2.x * p0.y + p0.x * p1.y - p2.x * p1.y - p0.x * p2.y + p1.x * p2.y;
        a0 = (std::fabs(denom) > eps) ? (1.0 / denom) : 0.0;
    }
}

bool Triangle::containsPoint(const Point& pt) const {
    if (projection == TriangleProjection::None || a0 == 0.0) {
        return false;
    }

    double a1 = 0.0;
    double a2 = 0.0;

    if (projection == TriangleProjection::YZ) {
        double y = pt.y, z = pt.z;
        double y0 = p0.y, z0 = p0.z, y1 = p1.y, z1 = p1.z, y2 = p2.y, z2 = p2.z;
        a1 = -a0 * (-y0 * z + y2 * z + y * z0 - y2 * z0 - y * z2 + y0 * z2);
        a2 = -a0 * (y0 * z - y1 * z - y * z0 + y1 * z0 + y * z1 - y0 * z1);
    } else if (projection == TriangleProjection::XZ) {
        double x = pt.x, z = pt.z;
        double x0 = p0.x, z0 = p0.z, x1 = p1.x, z1 = p1.z, x2 = p2.x, z2 = p2.z;
        a1 = -a0 * (-x0 * z + x2 * z + x * z0 - x2 * z0 - x * z2 + x0 * z2);
        a2 = -a0 * (x0 * z - x1 * z - x * z0 + x1 * z0 + x * z1 - x0 * z1);
    } else {
        double x = pt.x, y = pt.y;
        double x0 = p0.x, y0 = p0.y, x1 = p1.x, y1 = p1.y, x2 = p2.x, y2 = p2.y;
        a1 = -a0 * (-x2 * y0 + x * y0 + x0 * y2 - x * y2 - x0 * y + x2 * y);
        a2 =  a0 * (-x1 * y0 + x * y0 + x0 * y1 - x * y1 - x0 * y + x1 * y);
    }

    return (a1 >= 0.0) && (a2 >= 0.0) && ((a1 + a2) <= 1.0);
}