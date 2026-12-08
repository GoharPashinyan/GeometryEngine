#include "Geometry/point.h"
#include "Geometry/vector.h"

Point::Point(double x, double y, double z):m_p(x, y, z) {}
double Point::getX() const
{
    return m_p.getX();
}
double Point::getY() const
{
    return m_p.getY();
}
double Point::getZ() const
{
    return m_p.getZ();
}
void Point::setX(double x)
{
    m_p.setX(x);
}
void Point::setY(double y)
{
    m_p.setY(y);
}
void Point::setZ(double z) 
{
    m_p.setZ(z);
}
Point& Point::operator=(const Point& other)
{
    m_p = other.m_p;
    return *this;
}

bool Point::operator==(const Point& other) const
{
    return m_p == other.m_p;
}
