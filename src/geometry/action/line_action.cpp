#include "geometry/action/line_action.h"
#include "geometry/engine/line_engine.h"

LineAction::LineAction(
    SafeObject& safeObject,
    const Parser::LineData& data
)
    : m_safeObject(safeObject), m_data(data)
{}

int LineAction::execute()
{
    return LineEngine::create(m_safeObject, m_data.planeId, m_data.p1, m_data.p2);
}