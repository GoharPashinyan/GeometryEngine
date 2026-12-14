#pragma once

#include "geometry/safe_object.h"
#include "geometry/action/action.h"
#include "parser/parser.h"

class PointAction : public Action
{
private:
    SafeObject& m_safeObject;
    Point m_data;

public:
    PointAction(SafeObject&, const Point&);

    int execute() override;

    ~PointAction() override = default;
};