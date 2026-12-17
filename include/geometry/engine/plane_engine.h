#pragma once
#include "geometry/safe_object.h"
#include "geometry/kernel/point.h"
#include "geometry/kernel/plane.h"
#include "parser/parser.h"
namespace PlaneEngine
{
    void create(SafeObject&, Parser::PlaneData&);
    void update(SafeObject&, Parser::PlaneData&);
    void activate(SafeObject& m_safeObject, Parser::PlaneData& m_data);
    void deactivate(SafeObject&, Parser::PlaneData&);
    bool isValidPlane(Point, Point, Point, Point, double);
}












