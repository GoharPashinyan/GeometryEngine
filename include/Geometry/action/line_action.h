#pragma once
#include "Geometry/safe_object.h"
#include "Geometry/line.h"
#include "Geometry/action/action.h"

class LineAction : public Action
{
    SafeObject& m_safeObject;

public:
    LineAction(SafeObject& safeObject);

    int create(int planeId, Point p1, Point p2);

    bool isLineOnPlane(int planeId, Point p1, Point p2) const;
    ~LineAction() override = default;
};

