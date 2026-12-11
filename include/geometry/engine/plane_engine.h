#pragma once
#include "geometry/safe_object.h"
#include "geometry/kernel/point.h"
#include "geometry/kernel/plane.h"
namespace PlaneEngine
{
    int create(SafeObject& m_safeObject,const Point& position, const Point& x, const Point& y, const Point& z, double length);
    bool isValidPlane(Point position, Point x, Point y, Point z, double length);
    //Plane3D* activePlane(int);
}












