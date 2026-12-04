#pragma once

#include"Geometry/point.h"

class Line{
    Point m_p1, m_p2;

    public:
    Line() = delete;
    Line(Point, Point);
    Line(Line&);
    Line(Line &&) = delete;

    ~Line();


};
