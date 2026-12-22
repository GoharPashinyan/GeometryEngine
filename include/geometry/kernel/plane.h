#pragma once

#include "geometry/kernel/point.h"
#include "geometry/kernel/vector.h"
#include "parser/parser.h"
class Plane3D
{
    Point m_position;
    Point m_xDirection, m_yDirection, m_zDirection;
    double m_length;

    public:
    Plane3D() = delete;
    Plane3D(const Point&, const Point&, const Point&, const Point&, const double& length = 10.0);

    Parser::PlaneData getData() const;

    Point getPosition() const;
    Point getXDirection() const;
    Point getYDirection() const;
    Point getZDirection() const;
    double getLength() const;

    ~Plane3D() = default;
};