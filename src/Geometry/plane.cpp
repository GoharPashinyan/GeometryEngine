#include "Geometry/plane.h"
#include "Geometry/point.h"

Plane3D::Plane3D(Point point, Point xPosition, Point yPosition, Point zPosition, double length)
    : m_point(point), m_xPosition(xPosition), m_yPosition(yPosition), m_zPosition(zPosition), m_length(length) {}

