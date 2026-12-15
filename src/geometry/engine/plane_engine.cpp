#include <stdexcept>
#include <cmath>

#include "geometry/engine/plane_engine.h"
#include "exception/geometry_exception.h"
#include "parser/parser.h"


void PlaneEngine::create(SafeObject& m_safeObject, Parser::PlaneData& m_data)
{
    if (!PlaneEngine::isValidPlane(m_data.position, m_data.x, m_data.y, m_data.z, m_data.length))
    {
        throw GeometryException(ErrorType::InvalidPlaneParameters, "");
    }
    auto plane = std::make_unique<Plane3D>(m_data.position, m_data.x, m_data.y, m_data.z, m_data.length);
    m_data = plane->getData();
    m_data.id = m_safeObject.addPlane(std::move(plane));
}
void PlaneEngine::update(SafeObject& m_safeObject, Parser::PlaneData& m_data)
{
    // Գտնել data.id-ով Plane-ը և թարմացնել նրա տվյալները
}
bool PlaneEngine::isValidPlane(Point position, Point x, Point y, Point z, double length)
{
    if (length <= 0)
        return false;

// ստեղ բաց եմ թողել, posiition -ը պետք է լին հարթության վր ա

    if(x.cross(y) != z)
        return false;

    return true;
}

