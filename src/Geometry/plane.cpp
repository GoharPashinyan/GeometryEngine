#include "Geometry/plane.h"
#include "Geometry/point.h"

Plane3D::Plane3D(Point position, Point xDirection, Point yDirection, Point zDirection, double length)
    : m_position(position), m_xDirection(xDirection), m_yDirection(yDirection), m_zDirection(zDirection), m_length(length) {}

Point Plane3D::getPosition() const
{
    return m_position;
}

double Plane3D::getLength() const
{
    return m_length;
}

