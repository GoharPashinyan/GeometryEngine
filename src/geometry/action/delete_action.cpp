#include "geometry/action/delete_action.h"
#include "geometry/engine/delete_engine.h"

DeleteAction::DeleteAction(SafeObject& safeObject, Parser::DeleteData& data)
    : Action(safeObject, -1), m_data(data){}

void DeleteAction::execute()
{
    DeleteEngine::remove(m_safeObject, m_data);
}