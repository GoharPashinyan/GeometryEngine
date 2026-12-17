#pragma once

#include "geometry/safe_object.h"
#include "geometry/action/action.h"
#include "parser/parser.h"

class CircleAction : public Action
{
private:
    Parser::CircleData& m_data;

public:
    CircleAction(SafeObject&, Parser::CircleData&, int);

    void execute() override;

    ~CircleAction() override = default;
};