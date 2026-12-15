#pragma once

#include "geometry/safe_object.h"
#include "geometry/action/action.h"
#include "parser/parser.h"

class PointAction : public Action
{
private:
    Parser::PointData& m_data;
public:
    PointAction(SafeObject&, Parser::PointData&, int);

    void execute() override;

    ~PointAction() override = default;
};