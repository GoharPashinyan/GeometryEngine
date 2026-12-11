#pragma once

#include"geometry/kernel/point.h"

class Line{
    Point m_p1, m_p2;

    public:
    Line() = delete;
    Line(const Point&, const Point&);
    Line(const Line&);
    Line(Line &&) = delete;

    double Length() const;
    ~Line(){};
};
