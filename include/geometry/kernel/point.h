#pragma once
#include "geometry/kernel/vector.h"

class Point{

    Vector3D m_p;

    public:
    Point() = delete;
    Point(double, double, double);
    Point(const Point&) = default;
    double getX() const;
    double getY() const;
    double getZ() const;

    void setX(double);
    void setY(double);
    void setZ(double);
    void setData(const Point& p);

    Point cross(const Point&) const;
    double dot(const Point&) const;
    Point operator-(const Point&) const;
    Point& operator=(const Point&);
    Point operator*(double) const;
    Point operator+(const Point&) const;
    bool operator!=(const Point&) const;
    bool operator==(const Point&) const;

    ~Point(){};
};
