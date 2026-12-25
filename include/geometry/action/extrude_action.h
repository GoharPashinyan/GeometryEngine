#pragma once

#include "geometry/action/action.h"
#include "parser/parser.h"

class ExtrudeAction : public Action
{
    Parser::ExtrudeData& m_data;
public:
    ExtrudeAction(SafeObject& safeObject, Parser::ExtrudeData& data);
    void execute() override;   
};


