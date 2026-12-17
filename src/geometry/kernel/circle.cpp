#include "geometry/kernel/circle.h"

Circle::Circle(const Point& center, double radius, const Point& normal): m_center(center), m_radius(radius), m_normal(normal){}

Circle::Circle(const Circle& other): m_center(other.m_center), m_radius(other.m_radius), m_normal(other.m_normal){}

void Circle::setData(const Point& center, double radius, const Point& normal)
{
    m_center = center;
    m_radius = radius;
    m_normal = normal;
}