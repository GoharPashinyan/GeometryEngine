#include "geometry/action/point_action.h"
#include "geometry/engine/point_engine.h"

PointAction::PointAction(SafeObject& safeObject, Parser::PointData& data, int operation)
            : Action(safeObject, operation), m_data(data){}

void PointAction::execute()
{
    if(m_operation == 0)
        PointEngine::create(m_safeObject, m_data);
    else
        PointEngine::update(m_safeObject, m_data);
}