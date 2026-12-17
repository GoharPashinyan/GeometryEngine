
#include <cmath>
#include <iostream>
   
#include "geometry/kernel/plane.h"
#include "geometry/engine/point_engine.h"
#include "geometry/safe_object.h"
#include "exception/geometry_exception.h"
#include "parser/parser.h"

void PointEngine::create(SafeObject& m_safeObject, Parser::PointData& m_data)
{
    if(!m_safeObject.isActivePlane())
    {
        throw GeometryException(ErrorType::NoActivePlane,"No active plane");
    }

    int planeId = m_safeObject.getActivePlaneId();
    if(!isPointOnPlane(m_safeObject, planeId, m_data.x, m_data.y, m_data.z))
    {
        throw GeometryException(ErrorType::PointNotOnPlane, "The point is not on the plane.");    
    }
    auto point = std::make_unique<Point>(m_data.x, m_data.y, m_data.z);
    m_data.x = point->getX();
    m_data.y = point->getY();
    m_data.z = point->getZ();
    m_data.id = m_safeObject.addPoint(std::move(point), planeId);
}

void PointEngine::update(SafeObject& m_safeObject, Parser::PointData& m_data)
{
    auto point = m_safeObject.getPoint(m_data.id);
    if (point == nullptr)
    {
        throw GeometryException(ErrorType::InvalidPointID, "Point does not exist.");
    }
    if (!m_safeObject.isActivePlane())
    {
        throw GeometryException(ErrorType::NoActivePlane,"No active plane.");
    }
    if(m_safeObject.getActivePlaneId() != m_safeObject.getPlaneIdPoints(m_data.id))
    {
        throw GeometryException(ErrorType::OtherActivePlane, "This plane not active, you not can Point update");
    }

    int planeId = m_safeObject.getActivePlaneId();
    if (!isPointOnPlane(m_safeObject, planeId, m_data.x, m_data.y, m_data.z))
    {
        throw GeometryException(ErrorType::PointNotOnPlane, "The point is not on the plane.");
    }

    Point p(m_data.x, m_data.y, m_data.z);
    point->setData(p);
}
bool PointEngine::isPointOnPlane(SafeObject& m_safeObject, int planeId, const double x, const double y, const double z)
{
    Plane3D* plane = m_safeObject.getPlane(planeId);
    if (!plane)
    {
        return false; // Id ով plane գոյություն չունի
    }
    double half = plane->getLength()/2;
    Point p(x, y, z);
    Point direction = p - plane->getPosition();

    double localX = direction.dot(plane->getXDirection());
    double localY = direction.dot(plane->getYDirection());
    double localZ = direction.dot(plane->getZDirection());

    return std::abs(localX) <= half+eps && std::abs(localY) <= half+eps && std::abs(localZ) <= eps;
}