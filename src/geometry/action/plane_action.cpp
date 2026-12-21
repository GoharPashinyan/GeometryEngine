#include "geometry/action/plane_action.h"
#include "geometry/engine/plane_engine.h"
#include "exception/geometry_exception.h"

PlaneAction::PlaneAction(SafeObject& safeObject, Parser::PlaneData& data, int operation)
            : Action(safeObject, operation), m_data(data){}

void PlaneAction::execute()
{
    if (m_operation == 0)
        PlaneEngine::create(m_safeObject, m_data);
    else if (m_operation == -2)
        PlaneEngine::activate(m_safeObject, m_data);
    else if(m_operation == -3)
        PlaneEngine::deactivate(m_safeObject, m_data);
    else
        throw GeometryException(ErrorType::InvalidRequestFormat, "Invalid plane operation.");
}