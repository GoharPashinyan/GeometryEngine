#include "geometry/action/line_action.h"
#include "geometry/engine/line_engine.h"
#include "parser/parser.h"
LineAction::LineAction(SafeObject& safeObject, const Parser::LineData& data, int operation)
            : Action(safeObject, operation), m_data(data){}

void LineAction::execute()
{
    LineEngine::create(m_safeObject, m_data);
}