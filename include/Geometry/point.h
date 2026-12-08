#pragma once
#include "Geometry/vector.h"


class Point{

    Vector3D m_p;

    public:
    Point() = delete;
    Point(double x, double y, double z);
    
    double getX() const;
    double getY() const;
    double getZ() const;

    void setX(double x);
    void setY(double y);
    void setZ(double z);

    Point& operator=(const Point&);
    bool operator==(const Point&) const;

    ~Point(){};
};
