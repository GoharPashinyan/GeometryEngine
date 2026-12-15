#pragma once

#include "geometry/safe_object.h"
#include "geometry/action/action.h"
#include "parser/parser.h"

class LineAction : public Action
{
private:
    Parser::LineData m_data;

public:
    LineAction(SafeObject&, const Parser::LineData&, int);

    void execute() override;

    ~LineAction() override = default;
};