#include <stdexcept>
#include <cmath>

#include "geometry/engine/plane_engine.h"
#include "exception/geometry_exception.h"


int PlaneEngine::create(SafeObject& m_safeObject, const Point& position, const Point& x, const Point& y, const Point& z, double length)
{
    if (!PlaneEngine::isValidPlane(position, x, y, z, length))
    {
        throw GeometryException(ErrorType::InvalidPlaneParameters, "");
    }
    auto plane = std::make_unique<Plane3D>(position, x, y, z, length);

    int id = m_safeObject.addPlane(std::move(plane));
    return id;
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

