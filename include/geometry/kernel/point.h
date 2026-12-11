#pragma once
#include "geometry/kernel/vector.h"


class Point{

    Vector3D m_p;

    public:
    Point() = delete;
    Point(double, double, double);

    double getX() const;
    double getY() const;
    double getZ() const;

    void setX(double);
    void setY(double);
    void setZ(double);
    Point cross(const Point&) const;
    Point operator+(const double) const;
    Point operator-(const double) const;
    Point& operator=(const Point&);

    bool operator!=(const Point&) const;
    bool operator==(const Point&) const;
    bool operator >(const Point&) const;
    bool operator <(const Point&) const;

    ~Point(){};
};
