#include "Geometry/plane_action.h"

PlaneAction::PlaneAction(Action& action)
    : m_action(action) {}

int PlaneAction::create(Point point, Point x, Point y, Point z, double length)
{
    auto plane = std::make_unique<Plane3D>(point, x, y, z, length);

    return m_action.addPlane(std::move(plane));
}