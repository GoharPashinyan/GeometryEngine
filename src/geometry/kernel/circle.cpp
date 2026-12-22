#include "geometry/kernel/circle.h"

Circle::Circle(const Point& center,const Point& normal, double radius): m_center(center), m_normal(normal), m_radius(radius){}

void Circle::setData(const Point& center, const Point& normal, double radius)
{
    m_center = center; 
    m_normal = normal;
    m_radius = radius;
}
Parser::CircleData Circle::getData() const
{
    return {0, m_center, m_radius, m_normal};
}