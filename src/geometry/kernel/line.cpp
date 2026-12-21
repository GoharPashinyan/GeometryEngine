#include <cmath>

#include "geometry/kernel/line.h"
#include "exception/geometry_exception.h"

Line::Line(const Point& a, const Point& b): m_p1(a), m_p2(b) 
{
    if(a == b)
    {
        throw GeometryException(ErrorType::InvalidLineParameters, "The two points of the line cannot be the same.");
    }
}
double Line::Length() const
{
    double dx = m_p2.getX() - m_p1.getX();
    double dy = m_p2.getY() - m_p1.getY();
    double dz = m_p2.getZ() - m_p1.getZ();

    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

Parser::LineData Line::getData() const
{
    return {0, m_p1, m_p2};
}

void Line::setData(Point& p1, Point& p2)
{
    m_p1 = p1;
    m_p2 = p2;
}