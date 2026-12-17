#include "geometry/action/line_action.h"
#include "geometry/engine/line_engine.h"
#include "parser/parser.h"
LineAction::LineAction(SafeObject& safeObject, Parser::LineData& data, int operation)
            : Action(safeObject, operation), m_data(data){}

void LineAction::execute()
{
    if(m_operation == 0)
        LineEngine::create(m_safeObject, m_data);
    else
        LineEngine::update(m_safeObject, m_data);  
}