#include "geometry/action/circle_action.h"
#include "geometry/engine/circle_engine.h"
#include "parser/parser.h"

CircleAction::CircleAction(SafeObject& safeObject, Parser::CircleData& data, int operation): Action(safeObject, operation), m_data(data){}

void CircleAction::execute()
{
    if (m_operation == 0)
        CircleEngine::create(m_safeObject, m_data);
    else
        CircleEngine::update(m_safeObject, m_data);
}