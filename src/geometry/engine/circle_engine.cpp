#include <memory>
#include <utility>
#include <cmath>

#include "geometry/engine/circle_engine.h"
#include "geometry/kernel/circle.h"
#include "geometry/engine/point_engine.h"
#include "exception/geometry_exception.h"

void CircleEngine::create(SafeObject& m_safeObject, Parser::CircleData& m_data)
{
    if (!m_safeObject.isActivePlane())
    {
        throw GeometryException(ErrorType::NoActivePlane, "No active plane.");
    }
    else if (m_data.radius < 1e-4)
    {
        throw GeometryException(ErrorType::InvalidCircleParameters, "The radius can be 0.0001 or greater.");
    }

    int planeId = m_safeObject.getActivePlaneId();

    if (!isCircleOnPlane(m_safeObject, planeId, m_data.center, m_data.radius, m_data.normal))
    {
        throw GeometryException(ErrorType::CircleNotOnPlane, "The circle is not on the plane.");
    }

    auto circle = std::make_unique<Circle>(m_data.center, m_data.normal, m_data.radius);

    m_data.id = m_safeObject.addCircle(std::move(circle), planeId);
}
void CircleEngine::update(SafeObject& m_safeObject, Parser::CircleData& m_data)
{
    if (!m_safeObject.isActivePlane())
    {
        throw GeometryException(ErrorType::NoActivePlane, "No active plane");
    }

    Circle* circle = m_safeObject.getCircle(m_data.id);

    if (!circle)
    {
        throw GeometryException(ErrorType::InvalidCircleID, "No circle with this ID");
    }
    else if (m_data.radius < 1)
    {
        throw GeometryException(ErrorType::InvalidCircleParameters, "The radius can be 1 or greater.");
    }
    int planeId = m_safeObject.getActivePlaneId();

    if (m_safeObject.getPlaneIdCircles(m_data.id) != planeId)
    {
        throw GeometryException(ErrorType::CircleNotOnActivePlane, "The circle does not belong to the active plane.");
    }
    if (!isCircleOnPlane(m_safeObject, planeId, m_data.center, m_data.radius, m_data.normal))
    {
        throw GeometryException(ErrorType::CircleNotOnPlane, "The circle is not on the plane.");
    }

    circle->setData(m_data.center, m_data.normal, m_data.radius);
}
bool CircleEngine::isCircleOnPlane(SafeObject& m_safeObject, int planeId, 
                    const Point& center, double radius, const Point& normal)
{
    Plane3D* plane = m_safeObject.getPlane(planeId);

    if (plane == nullptr)
    {
        return false;
    }

    // Check normal
    double normalLength = std::sqrt(normal.dot(normal));

    if (normalLength <= eps)
    {
        throw GeometryException(ErrorType::CircleNormalInvalid, " Circle normal vector is invalid");
    }
    double dot = normal.dot(plane->getZDirection()) / normalLength;

    if (std::abs(std::abs(dot) - 1) > eps)
    {
        return false;
    }
    // Calculate boundari points
    Point p1 = center + plane->getXDirection() * radius;
    Point p2 = center - plane->getXDirection() * radius;

    Point p3 = center + plane->getYDirection() * radius;
    Point p4 = center - plane->getYDirection() * radius;
    // Check boundari points
    return PointEngine::isPointOnPlane(m_safeObject, planeId, p1.getX(), p1.getY(), p1.getZ()) &&
           PointEngine::isPointOnPlane(m_safeObject, planeId, p2.getX(), p2.getY(), p2.getZ()) &&
           PointEngine::isPointOnPlane(m_safeObject, planeId, p3.getX(), p3.getY(), p3.getZ()) &&
           PointEngine::isPointOnPlane(m_safeObject, planeId, p4.getX(), p4.getY(), p4.getZ());
}
