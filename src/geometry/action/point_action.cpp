#include "geometry/action/point_action.h"
#include "geometry/engine/point_engine.h"

PointAction::PointAction(SafeObject& safeObject, const Point& data)
            :m_safeObject(safeObject), m_data(data){}

int PointAction::execute()
{
    return PointEngine::create(m_safeObject, m_data.getX(), m_data.getY(), m_data.getZ());
}