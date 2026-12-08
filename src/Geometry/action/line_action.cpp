#include "Geometry/action/line_action.h"
#include <Geometry/plane.h>
#include <stdexcept>

LineAction::LineAction(SafeObject& safeObject)
    : m_safeObject(safeObject) {}

int LineAction::create(int planeId, Point p1, Point p2)
{
    if(m_safeObject.getPlane(planeId) == nullptr)
    {
        throw std::invalid_argument("Plane with the given ID does not exist.");
    }
    else if(p1 == p2)
    {
        throw std::invalid_argument("The two points of the line cannot be the same.");
    }
    else if(!isLineOnPlane(planeId, p1, p2))
    {
        throw std::invalid_argument("The line is not on the specified plane.");
    }
    auto line = std::make_unique<Line>(p1, p2);

    return m_safeObject.addLine(std::move(line), planeId);
}

bool LineAction::isLineOnPlane(int planeId, Point p1, Point p2) const
{
    Plane3D* plane = m_safeObject.getPlane(planeId);
    if (!plane)
    {
        return false; // Id ով plane գոյություն չունի
    }
    Point downPoint = plane->getPosition() - (plane->getLength()) / 2;
    Point upPoint = plane->getPosition() + (plane->getLength()) / 2;

    if(p1 > downPoint && p1 < upPoint && p2 > downPoint && p2 < upPoint)
    {
        return true;
    }
    return false;
}
