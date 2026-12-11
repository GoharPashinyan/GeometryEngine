#include "geometry/action/plane_action.h"
#include "geometry/engine/plane_engine.h"
#include <stdexcept>
#include <cmath>

PlaneAction::PlaneAction(SafeObject& safeObject, Parser::PlaneData& data) : m_safeObject(safeObject), m_data(data){}

int PlaneAction::execute()
{
    return PlaneEngine::create(m_safeObject, m_data.point, m_data.x, m_data.y, m_data.z, m_data.length);

}