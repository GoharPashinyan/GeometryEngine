#pragma once

#include "geometry/safe_object.h"
#include "geometry/action/action.h"
#include "parser/parser.h"

class PlaneAction : public Action
{
    Parser::PlaneData& m_data;

public:
    PlaneAction(SafeObject&, Parser::PlaneData&, int);

    void execute() override;

    ~PlaneAction() override = default;
};

