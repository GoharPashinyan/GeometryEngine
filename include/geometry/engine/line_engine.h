
#pragma once

#include "geometry/safe_object.h"
#include "geometry/kernel/point.h"

namespace LineEngine
{
    int create(SafeObject&, int, const Point&, const Point&);
    bool isLineOnPlane(SafeObject&, int, const Point&, const Point&);
}
