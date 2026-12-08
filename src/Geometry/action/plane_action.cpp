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

bool PlaneAction::isValidPlane(Point point, Point x, Point y, Point z, double length) const    // կարա սխալ լինի, բայց հետո կստուգեմ
{
    if (length <= 0)
        return false;

    if (point == x || point == y || point == z || x == y || x == z || y == z)
        return false;

    Vector3D v1(x.getX() - point.getX(), x.getY() - point.getY(), x.getZ() - point.getZ());
    Vector3D v2(y.getX() - point.getX(), y.getY() - point.getY(), y.getZ() - point.getZ());
    Vector3D v3(z.getX() - point.getX(), z.getY() - point.getY(), z.getZ() - point.getZ());

    double dotProduct1 = v1.dot(v2);
    double dotProduct2 = v1.dot(v3);
    double dotProduct3 = v2.dot(v3);

    if (std::abs(dotProduct1) < eps && std::abs(dotProduct2) < eps && std::abs(dotProduct3) < eps)
        return false;

    return true;
}