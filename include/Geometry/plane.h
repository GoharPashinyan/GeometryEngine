#pragma once
#include "Geometry/point.h"
#include "Geometry/vector.h"

class Plane3D
{
    Point m_xDirection, m_yDirection, m_zDirection;
    Point m_position;
    double m_length;

    public:
    Plane3D() = delete;
    Plane3D(Point position, Point xDirection, Point yDirection, Point zDirection, double length = 1.0);

    //Plane3D(Vector3D&, Point&) = delete;
    //Plane3D(Vector3D&&, Point&&) = delete;
    Point getPosition() const;
    double getLength() const;

    Vector3D getNormalVector() const;


    ~Plane3D() = default;

    bool parallel(const Plane3D&) const;

};