#pragma once
#include "Geometry/safe_object.h"
#include "Geometry/plane.h"
#include "Geometry/action/action.h"

class PlaneAction : public Action
{
    SafeObject& m_safeObject;

    bool isValidPlane(Point point, Point x, Point y, Point z, double length) const;
public:
    PlaneAction(SafeObject& safeObject);

    int create(Point point, Point x, Point y, Point z, double length);

    ~PlaneAction() override = default;
};

