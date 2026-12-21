#pragma once

#include "geometry/safe_object.h"
#include "parser/parser.h"

namespace DeleteEngine
{
    void remove(SafeObject& m_safeObject, Parser::DeleteData& m_data);
}