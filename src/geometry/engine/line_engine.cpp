#include "geometry/engine/line_engine.h"
#include "geometry/kernel/line.h"
#include "geometry/kernel/plane.h"
#include <stdexcept>
#include <memory>
#include <utility>

int LineEngine::create(SafeObject& m_safeObject, int planeId, const Point& p1, const Point& p2)
{
    if (m_safeObject.getPlane(planeId) == nullptr)
    {
        throw std::invalid_argument("Plane with the given ID does not exist.");
    }
    else if (p1 == p2)
    {
        throw std::invalid_argument("The two points of the line cannot be the same.");
    }
    else if (!isLineOnPlane(m_safeObject, planeId, p1, p2))
    {
        throw std::invalid_argument("The line is not on the specified plane.");
    }

    auto line = std::make_unique<Line>(p1, p2);

    return m_safeObject.addLine(std::move(line), planeId);
}

bool LineEngine::isLineOnPlane(SafeObject& m_safeObject, int planeId, const Point& p1, const Point& p2)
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