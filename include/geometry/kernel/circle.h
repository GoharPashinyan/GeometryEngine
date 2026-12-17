#pragma once

#include "geometry/kernel/point.h"

class Circle
{
private:
    double m_radius;
    Point m_center;
    Point m_normal;

public:
    Circle() = delete;

    Circle(const Point& center, double radius, const Point& normal);
 
    void setData(const Point& center, double radius, const Point& normal);
    Circle(const Circle& other);
    Circle(Circle&& other) = delete;

};