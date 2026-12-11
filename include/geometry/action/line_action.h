#pragma once

#include "geometry/safe_object.h"
#include "geometry/action/action.h"
#include "parser/parser.h"

class LineAction : public Action
{
private:
    SafeObject& m_safeObject;
    Parser::LineData m_data;

public:
    LineAction(SafeObject&, const Parser::LineData&);

    int execute() override;

    ~LineAction() override = default;
};