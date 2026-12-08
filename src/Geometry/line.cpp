
#include "Geometry/line.h"
#include "Geometry/point.h"
#include <cmath>

Line::Line(Point a, Point b): m_p1(a), m_p2(b) {}
Line::Line(const Line &other): m_p1(other.m_p1), m_p2(other.m_p2) {}

double Line::Length() const
{
    double dx = m_p2.getX() - m_p1.getX();
    double dy = m_p2.getY() - m_p1.getY();
    double dz = m_p2.getZ() - m_p1.getZ();

    return std::sqrt(dx * dx + dy * dy + dz * dz);
}