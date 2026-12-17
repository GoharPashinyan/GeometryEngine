#include <stdexcept>
#include <cmath>

#include "geometry/engine/plane_engine.h"
#include "exception/geometry_exception.h"
#include "parser/parser.h"


void PlaneEngine::create(SafeObject& m_safeObject, Parser::PlaneData& m_data)
{
    if (m_safeObject.isActivePlane())
    {
        throw GeometryException(ErrorType::PlaneAlreadyActive,"Have a active plane, cannot new pleane create.");
    }
    if (!PlaneEngine::isValidPlane(m_data.position, m_data.x, m_data.y, m_data.z, m_data.length))
    {
        throw GeometryException(ErrorType::InvalidPlaneParameters, "Invalid plane parameters");
    }
    auto plane = std::make_unique<Plane3D>(m_data.position, m_data.x, m_data.y, m_data.z, m_data.length);
    m_data = plane->getData();
    m_data.id = m_safeObject.addPlane(std::move(plane));
    m_safeObject.setActivePlane(m_data.id);
}
void PlaneEngine::update(SafeObject& m_safeObject, Parser::PlaneData& m_data)
{}
void PlaneEngine::activate(SafeObject& m_safeObject, Parser::PlaneData& m_data)
{
    Plane3D* plane = m_safeObject.getPlane(m_data.id);

    if (!plane)
    {
        throw GeometryException(ErrorType::InvalidPlaneID, "Invalid plane ID.");
    }
    if (m_safeObject.isActivePlane())
    {
        throw GeometryException(ErrorType::PlaneAlreadyActive,"Have a active plane, cannot new plane activate.");
    }

    m_safeObject.setActivePlane(m_data.id);
}
void PlaneEngine::deactivate(SafeObject& safeObject, Parser::PlaneData& data)
{
    Plane3D* plane = safeObject.getPlane(data.id);

    if (!plane)
    {
        throw GeometryException(ErrorType::InvalidPlaneID, "Invalid plane ID.");
    }
    if (!safeObject.isActivePlane())
    {
        throw GeometryException(ErrorType::NoActivePlane, "There is no active plane.");
    }
    if (safeObject.getActivePlaneId() != data.id)
    {
        throw GeometryException(ErrorType::InvalidPlaneID, "This plane is not active.");
    }

    safeObject.deactivatePlane();
}
bool PlaneEngine::isValidPlane(Point position, Point x, Point y, Point z, double length)
{
    if (length <= 0)
        return false;
    // Top
    if (x == Point(1, 0, 0) && y == Point(0,1,0) && z == Point(0,0,1) && position.getZ() == 0)
        return true;
    // Bottom
    if (x == Point(1,0,0) && y == Point(0, -1, 0) && z == Point(0,0,-1) && position.getZ() == 0)
        return true;
    // Front
    if (x == Point(1,0,0) && y == Point(0,0,-1) && z == Point(0,1,0) && position.getY() == 0)
        return true;
    // Back
    if (x == Point(1,0,0) && y == Point(0,0,1) && z == Point(0,-1,0) && position.getY() == 0)
        return true;
    // Right
    if (x == Point(0,1,0) && y == Point(0,0,1) && z == Point(1,0,0) && position.getX() == 0)
        return true;
    // Left
    if (x == Point(0,1,0) && y == Point(0,0,-1) && z == Point(-1,0,0) && position.getX() == 0)
        return true;

    return false;
}

