#include "geometry/action/plane_action.h"
#include "geometry/engine/plane_engine.h"
#include "exception/geometry_exception.h"

PlaneAction::PlaneAction(SafeObject& safeObject, Parser::PlaneData& data, int operation)
            : Action(safeObject, operation), m_data(data){}

void PlaneAction::execute()
{
    switch(m_operation)
    {
        case 0:
            PlaneEngine::create(m_safeObject, m_data);
            break;
        case 1:
            // Update
            break;
        default:
            throw GeometryException(ErrorType::InvalidRequestFormat, "Unknown operation.");
    }
}