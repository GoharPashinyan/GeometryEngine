#pragma once
#include "geometry/safe_object.h"
#include "geometry/action/action.h"
#include "parser/parser.h"
class PlaneAction : public Action
{
    SafeObject& m_safeObject;
    Parser::PlaneData& m_data;

public:
    PlaneAction(SafeObject&, Parser::PlaneData&);

    int execute() override;

    ~PlaneAction() override = default;
};

