#pragma once

#include "parser/parser.h"

class SafeObject;
class Point;
namespace PointEngine
{
    void create(SafeObject&, Parser::PointData&);
    void update(SafeObject&, Parser::PointData&);
    bool isPointOnPlane(SafeObject&, int, const double, const double, const double);
}