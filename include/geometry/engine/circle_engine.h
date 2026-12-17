#pragma once

#include "geometry/safe_object.h"
#include "geometry/kernel/point.h"
#include "parser/parser.h"

namespace CircleEngine
{
    void create(SafeObject&, Parser::CircleData&);
    void update(SafeObject&, Parser::CircleData&);
    bool isCircleOnPlane(SafeObject&, int, const Point&, double, const Point&);
}