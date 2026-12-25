#include <memory>
#include <utility>

#include "geometry/engine/extrude_engine.h"
#include "exception/geometry_exception.h"
#include "geometry/kernel/circle.h"
#include "geometry/kernel/solid_body.h"

void ExtrudeEngine::extrude(SafeObject& m_safeObject, Parser::ExtrudeData& m_data)
{
    int planeId = 0;
    if(m_safeObject.isActivePlane())
    {
        planeId = m_safeObject.getActivePlaneId();
    }
    else
        throw GeometryException(ErrorType::NoActivePlane, "No active plane.");

    int idCircle = 0;
    int idPolygon = 0;

    for (const auto& id : m_data.ids)
    {
        if(m_safeObject.getCircle(id) != nullptr)
        {
            idCircle++;
            if(m_safeObject.getPlaneIdCircles(id) != planeId)
            {
                throw GeometryException(ErrorType::InvalidObjectID, "The circle is not on the active plane.");
            }
        }
        else if(m_safeObject.getLine(id) != nullptr)
        {
            idPolygon++;
            if(m_safeObject.getPlaneIdLines(id) != planeId)
            {
                throw GeometryException(ErrorType::InvalidObjectID, "The line is not on the active plane.");
            }
        }
        else
            throw GeometryException(ErrorType::InvalidObjectID, "Object ID must belong to a line or a circle.");

        if(idPolygon != 0 && idCircle != 0)
        {
            throw GeometryException(ErrorType::InvalidRequestFormat, "Lines and circles cannot be extruded together.");
        }
        if(idCircle > 1)
        {
            throw GeometryException(ErrorType::InvalidRequestFormat, "Only one circle can be extruded at a time.");
        }
    }

    if(idCircle == 1)
    {
        extrudeCircle(m_safeObject, m_data);
    }
    else
    {
        if(idPolygon < 3)
        {
            throw GeometryException(ErrorType::InvalidRequestFormat, "At least three lines are required for extrusion.");
        }
        extrudePolygon(m_safeObject, m_data);
    }
}
void ExtrudeEngine::extrudePolygon(SafeObject& m_safeObject, Parser::ExtrudeData& m_data)
{
    m_data.ids.
    for (const auto& id : m_data.ids)
    {
        Line* line = m_safeObject.getLine(id);

    }


}
void ExtrudeEngine::extrudeCircle(SafeObject& m_safeObject, Parser::ExtrudeData& m_data)
{
    Circle* circle = m_safeObject.getCircle(m_data.ids[0]);
    if(circle == nullptr)
    {
        throw GeometryException(ErrorType::InvalidObjectID, "Invalid circle ID.");
    }

    Point circleCenter = circle->getCenter();
    Point circleNormal = circle->getNormal();
    double circleRadius = circle->getRadius();

    Point oppositeNormal(-circleNormal.getX(), -circleNormal.getY(), -circleNormal.getZ());

    if(m_data.direction != circleNormal && m_data.direction != oppositeNormal)
    {
        throw GeometryException(ErrorType::InvalidRequestFormat, "Invalid extrude direction.");
    }
    // New center
    double x = circleCenter.getX() + m_data.direction.getX() * m_data.height;
    double y = circleCenter.getY() + m_data.direction.getY() * m_data.height;
    double z = circleCenter.getZ() + m_data.direction.getZ() * m_data.height;

    Point newCenter(x, y, z);
    Point reverseDirection(-m_data.direction.getX(), -m_data.direction.getY(), -m_data.direction.getZ());

    // Bottom edge
    Parser::EdgeData bottomEdge;
    bottomEdge.center = circleCenter;
    bottomEdge.normal = reverseDirection;
    bottomEdge.radius = circleRadius;
    // Top edge
    Parser::EdgeData topEdge;
    topEdge.center = newCenter;
    topEdge.normal = m_data.direction;
    topEdge.radius = circleRadius;
    // Bottom face
    Parser::FaceData bottomFace;
    bottomFace.type = "planar";
    bottomFace.edges.push_back(bottomEdge);
    // Top face
    Parser::FaceData topFace;
    topFace.type = "planar";
    topFace.edges.push_back(topEdge);
    // Sureface
    Parser::FaceData sureFace;
    sureFace.type = "cylindrical";

    bottomEdge.normal = m_data.direction;
    topEdge.normal = reverseDirection;

    sureFace.edges.push_back(bottomEdge);
    sureFace.edges.push_back(topEdge);

    // SolidBody
    auto solid = std::make_unique<SolidBody>(m_data.direction, m_data.height);

    solid->addFace(bottomFace);
    solid->addFace(topFace);
    solid->addFace(sureFace);

    m_data.solid = solid->getData();
    int planeId = m_safeObject.getActivePlaneId();
    m_data.solid.id = m_safeObject.addSolid(std::move(solid), planeId);
}