#pragma once

#include"geometry/kernel/point.h"
#include "parser/parser.h"

class Line{
    Point m_p1, m_p2;

    public:
    Line() = delete;
    Line(const Point&, const Point&);
    Line(const Line&) = delete;
    Line(Line &&) = delete;

    Parser::LineData getData() const;
    void setData(Point& p1, Point& p2);

    double Length() const;
    ~Line(){};
};
