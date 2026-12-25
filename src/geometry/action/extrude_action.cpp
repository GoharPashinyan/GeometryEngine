#include "geometry/action/extrude_action.h"
#include "geometry/engine/extrude_engine.h"

ExtrudeAction::ExtrudeAction(SafeObject& safeObject, Parser::ExtrudeData& data): Action(safeObject, -1), m_data(data){}

void ExtrudeAction::execute()
{
    ExtrudeEngine::extrude(m_safeObject, m_data);
}