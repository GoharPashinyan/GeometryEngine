#pragma once

#include "geometry/kernel/point.h"
#include "parser/parser.h"
class Circle
{
private:
    double m_radius;
    Point m_center;
    Point m_normal;

public:
    Circle() = delete;

    Circle(const Point& center, double radius, const Point& normal);
    Circle(const Circle& other) = delete;
    Circle(Circle&& other) = delete;

    void setData(const Point& center, double radius, const Point& normal);
    Parser::CircleData getData() const;
};