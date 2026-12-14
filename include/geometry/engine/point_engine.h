#pragma once

class SafeObject;
class Point;
namespace PointEngine
{
    int create(SafeObject&, const double&, const double&, const double&);
    bool isPointOnPlane(SafeObject&, int, const double, const double, const double);
}