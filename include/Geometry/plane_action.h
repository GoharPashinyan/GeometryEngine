#pragma once
#include "Geometry/action.h"
#include "Geometry/plane.h"

class PlaneAction
{
    Action& m_action;

public:
    PlaneAction(Action& action);

    int create(Point point, Point x, Point y, Point z, double length);
};

