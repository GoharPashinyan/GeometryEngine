#include "geometry/kernel/point.h"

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

void Point::setData(const Point& p)
{
    m_p.setX(p.getX());
    m_p.setY(p.getY());
    m_p.setZ(p.getZ());
}
double Point::dot(const Point& other) const
{
    return m_p.dot(other.m_p);
}
Point Point::cross(const Point& other) const
{
    Vector3D crossProduct = m_p.cross(other.m_p);
    return Point(crossProduct.getX(), crossProduct.getY(), crossProduct.getZ());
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
bool Point::operator!=(const Point& other) const
{
    return !(*this == other);
}
Point Point::operator-(const Point& other) const
{
    return Point(m_p.getX() - other.m_p.getX(), 
                 m_p.getY() - other.m_p.getY(), 
                 m_p.getZ() - other.m_p.getZ());
}
Point Point::operator*(double number) const
{
    return Point(getX() * number, getY() * number, getZ() * number);
}
Point Point::operator+(const Point& other) const
{
    return Point(getX() + other.getX(), getY() + other.getY(), getZ() + other.getZ());
}