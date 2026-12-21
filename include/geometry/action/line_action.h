#pragma once

#include "geometry/safe_object.h"
#include "geometry/action/action.h"
#include "parser/parser.h"

class LineAction : public Action
{
    Parser::LineData& m_data;
public:
    LineAction(SafeObject&, Parser::LineData&, int);

    void execute() override;

    ~LineAction() override = default;
};