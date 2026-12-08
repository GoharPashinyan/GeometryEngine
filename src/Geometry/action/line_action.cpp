#include "Geometry/action/line_action.h"
#include <stdexcept>

LineAction::LineAction(SafeObject& safeObject)
    : m_safeObject(safeObject) {}

int LineAction::create(int planeId, Point p1, Point p2)
{
    if(m_safeObject.getPlane(planeId) == nullptr)
    {
        throw std::invalid_argument("Plane with the given ID does not exist.");
    }
   // auto plane = m_safeObject.getPlane(planeId);

    auto line = std::make_unique<Line>(p1, p2);
    
    return m_safeObject.addLine(std::move(line));
}


