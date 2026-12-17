
#pragma once

#include "geometry/safe_object.h"
#include "geometry/kernel/point.h"
#include "parser/parser.h"

namespace LineEngine
{
    void create(SafeObject&, Parser::LineData&);
    void update(SafeObject&, Parser::LineData&);
    bool isLineOnPlane(SafeObject&, int, const Point&, const Point&);
}
