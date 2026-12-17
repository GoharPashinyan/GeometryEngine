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
    else if (m_data.radius <= 0)
    {
        throw GeometryException(ErrorType::InvalidCircleParameters, "Radius must be positive.");
    }

    int planeId = m_safeObject.getActivePlaneId();

    if (!isCircleOnPlane(m_safeObject, planeId, m_data.center, m_data.radius, m_data.normal))
    {
        throw GeometryException(ErrorType::CircleNotOnPlane, "The circle is not on the plane.");
    }

    auto circle = std::make_unique<Circle>(m_data.center, m_data.radius, m_data.normal);

    m_data.id = m_safeObject.addCircle(std::move(circle), planeId);
}
void CircleEngine::update(SafeObject& m_safeObject, Parser::CircleData& m_data)
{

}
bool CircleEngine::isCircleOnPlane(SafeObject&, int, const Point&, double, const Point&)
{
    //դեռ գրած չի
    return true;
}
