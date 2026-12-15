#pragma once
#include "geometry/kernel/point.h"
#include "geometry/kernel/vector.h"
#include "parser/parser.h"
class Plane3D
{
    Point m_xDirection, m_yDirection, m_zDirection;
    Point m_position;
    double m_length;

    public:
    Plane3D() = delete;
    Plane3D(const Point&, const Point&, const Point&, const Point&, const double& length = 1.0);

    //Plane3D(Vector3D&, Point&) = delete;
    //Plane3D(Vector3D&&, Point&&) = delete;
    Parser::PlaneData getData() const;

    Point getPosition() const;
    Point getXDirection() const;
    Point getYDirection() const;
    Point getZDirection() const;
    double getLength() const;

    Vector3D getNormalVector() const;


    ~Plane3D() = default;

    bool parallel(const Plane3D&) const;

};