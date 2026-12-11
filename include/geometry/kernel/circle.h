#pragma once

class Point;
class Circle
{
    double m_radius;
    Point m_center;

    Circle() = delete;
    Circle(conat Point&, double);
    Circle(const Circle&);
    Circle(const Circle&&) = delete;

}