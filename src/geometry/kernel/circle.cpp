#include "geometry/kernel/circle.h"

Circle::Circle(const Point& center, double radius, const Point& normal): m_center(center), m_radius(radius), m_normal(normal){}

void Circle::setData(const Point& center, double radius, const Point& normal)
{
    m_center = center;
    m_radius = radius;
    m_normal = normal;
}
Parser::CircleData Circle::getData() const
{
    return {0, m_center, m_radius, m_normal};
}