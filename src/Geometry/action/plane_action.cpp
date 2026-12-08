#include "Geometry/action/plane_action.h"
#include <stdexcept>
#include <cmath>

PlaneAction::PlaneAction(SafeObject& safeObject)
    : m_safeObject(safeObject) {}
    
int PlaneAction::create(Point point, Point x, Point y, Point z, double length)
{
    if (!isValidPlane(point, x, y, z, length))
    {
        throw std::invalid_argument("Invalid plane parameters.");
    }
    auto plane = std::make_unique<Plane3D>(point, x, y, z, length);

    int id = m_safeObject.addPlane(std::move(plane));
    return id;
}

bool PlaneAction::isValidPlane(Point position, Point x, Point y, Point z, double length) const
{
    if (length <= 0)
        return false;

// ստեղ բաց եմ թողել, posiition -ը պետք է լինի հարթության վր ա

    if(x.cross(y) != z)
        return false;

    return true;
}