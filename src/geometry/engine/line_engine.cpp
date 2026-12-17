#include <stdexcept>
#include <memory>
#include <utility>

#include "geometry/engine/line_engine.h"
#include "geometry/kernel/line.h"
#include "geometry/engine/point_engine.h"
#include "exception/geometry_exception.h"

void LineEngine::create(SafeObject& m_safeObject, Parser::LineData& m_data)
{
    if (!m_safeObject.isActivePlane())
    {
        throw GeometryException(ErrorType::NoActivePlane,"No active plane.");
    }
    else if (m_data.p1 == m_data.p2)
    {
        throw GeometryException(ErrorType::InvalidLineParameters, "The two points of the line cannot be the same.");
    }

    int planeId = m_safeObject.getActivePlaneId();
    if (!isLineOnPlane(m_safeObject, planeId, m_data.p1, m_data.p2))
    {
        throw GeometryException(ErrorType::LineNotOnPlane, "The line is not on the plane.");
    }

    auto line = std::make_unique<Line>(m_data.p1, m_data.p2);
    m_data = line->getData();
    m_data.id = m_safeObject.addLine(std::move(line), planeId);
}
void LineEngine::update(SafeObject& m_safeObject, Parser::LineData& m_data)
{
    auto line = m_safeObject.getLine(m_data.id);
    if (line == nullptr)
    {
        throw GeometryException(ErrorType::InvalidLineID, "Line does not exist.");
    }
    if (!m_safeObject.isActivePlane())
    {
        throw GeometryException(ErrorType::NoActivePlane,"No active plane.");
    }
    if(m_safeObject.getActivePlaneId() != m_safeObject.getPlaneIdLines(m_data.id))
    {
        throw GeometryException(ErrorType::OtherActivePlane, "This plane not active, you not can line update");
    }
    else if (m_data.p1 == m_data.p2)
    {
        throw GeometryException(ErrorType::InvalidLineParameters, "The two points of the line cannot be the same.");
    }

    int planeId = m_safeObject.getActivePlaneId();
    if (!isLineOnPlane(m_safeObject, planeId, m_data.p1, m_data.p2))
    {
        throw GeometryException(ErrorType::LineNotOnPlane, "The line is not on the plane.");
    }

    line->setData(m_data.p1, m_data.p2);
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