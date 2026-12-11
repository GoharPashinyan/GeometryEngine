#include "geometry/kernel/plane.h"
#include "geometry/kernel/point.h"

Plane3D::Plane3D(const Point& position, const Point& xDirection, const Point& yDirection, const Point& zDirection, const double& length)
    : m_position(position), m_xDirection(xDirection), m_yDirection(yDirection), m_zDirection(zDirection), m_length(length) {}

Point Plane3D::getPosition() const
{
    return m_position;
}

double Plane3D::getLength() const
{
    return m_length;
}

