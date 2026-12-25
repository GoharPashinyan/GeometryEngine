#include "geometry/kernel/solid_body.h"

SolidBody::SolidBody(const Point& direction, double height)
    : m_direction(direction), m_height(height){}

void SolidBody::addFace(const Parser::FaceData& face)
{
    m_faces.push_back(face);
}

Parser::SolidData SolidBody::getData() const
{
    return {
        0,
        m_direction,
        m_height,
        m_faces
    };
}