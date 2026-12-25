#pragma once

#include "geometry/kernel/point.h"
#include "parser/parser.h"
class Circle
{
private:
    Point m_center;
    Point m_normal;
    double m_radius;

public:
    Circle() = delete;

    Circle(const Point& center, const Point& normal, double radius);
    Circle(const Circle& other) = delete;
    Circle(Circle&& other) = delete;

    Point getCenter();
    Point getNormal();
    double getRadius();

    void setData(const Point& center, const Point& normal, double radius);
    Parser::CircleData getData() const;
};