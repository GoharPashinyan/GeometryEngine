#include "Geometry/kernel/circle.cpp"

Circle::Circle(const Point& center, double radius): m_center(center), m_radius(radius){}

Circle::Circle(const Circle& other): m_center(other.m_center), m_radius(other.m_radius){}

