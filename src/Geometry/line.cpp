
#include "Geometry/line.h"
#include "Geometry/point.h"

Line::Line(Point a, Point b): m_p1(a), m_p2(b) {}
Line::Line(Line &other): m_p1(other.m_p1), m_p2(other.m_p2) {}
