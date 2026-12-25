#pragma once

#include "geometry/safe_object.h"
#include "parser/parser.h"

namespace ExtrudeEngine
{
    void extrude(SafeObject& m_safeObject, Parser::ExtrudeData& m_data);
    void extrudePolygon(SafeObject& m_safeObject, Parser::ExtrudeData& m_data);
    void extrudeCircle(SafeObject& m_safeObject, Parser::ExtrudeData& m_data);
}