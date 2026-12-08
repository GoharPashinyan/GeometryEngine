#include "Geometry/plane.h"
#include "Geometry/point.h"

Plane3D::Plane3D(Point position, Point xDirection, Point yDirection, Point zDirection, double length)
    : m_point(position), m_xDirection(xDirection), m_yDirection(yDirection), m_zDirection(zDirection), m_length(length) {}

