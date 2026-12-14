#include <stdexcept>
#include <memory>
#include <utility>

#include "geometry/engine/line_engine.h"
#include "geometry/kernel/line.h"
#include "geometry/engine/point_engine.h"
#include "exception/geometry_exception.h"

int LineEngine::create(SafeObject& m_safeObject, const Point& p1, const Point& p2)
{
    if (!m_safeObject.isActivePlane())
    {
        throw GeometryException(ErrorType::NoActivePlane,"No active plane.");
    }
    else if (p1 == p2)
    {
        throw GeometryException(ErrorType::InvalidLineParameters, "The two points of the line cannot be the same.");
    }

    int planeId = m_safeObject.getActivePlaneId();
    if (!isLineOnPlane(m_safeObject, planeId, p1, p2))
    {
        throw GeometryException(ErrorType::LineNotOnPlane, "The line is not on the plane.");
    }

    auto line = std::make_unique<Line>(p1, p2);
    return m_safeObject.addLine(std::move(line), planeId);
}

bool LineEngine::isLineOnPlane(SafeObject& m_safeObject, int planeId, const Point& p1, const Point& p2)
{
    Plane3D* plane = m_safeObject.getPlane(planeId);
    if (plane == nullptr)
    {
        return false; // Id ով plane գոյություն չունի
    }
    return PointEngine::isPointOnPlane(m_safeObject, planeId, p1.getX(), p1.getY(), p1.getZ())
        && PointEngine::isPointOnPlane(m_safeObject, planeId, p2.getX(), p2.getY(), p2.getZ());
}