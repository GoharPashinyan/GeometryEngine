#pragma once
#include "Geometry/point.h"
#include "Geometry/vector.h"

class Plane3D
{
    Point m_xPosition, m_yPosition, m_zPosition;
    Point m_point;
    double m_length;

    public:
    Plane3D() = delete;
    Plane3D(Point point, Point xPosition, Point yPosition, Point zPosition, double length = 1.0);

    //Plane3D(Vector3D&, Point&) = delete;
    //Plane3D(Vector3D&&, Point&&) = delete;
    
    ~Plane3D() = default;

    bool parallel(const Plane3D&) const;

};