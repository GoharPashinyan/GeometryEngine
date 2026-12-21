
#include "geometry/engine/delete_engine.h"
#include "exception/geometry_exception.h"

void DeleteEngine::remove(SafeObject& m_safeObject, Parser::DeleteData& m_data)
{
    bool hasPlanes = false;
    bool hasObjects = false;

    // Check IDs and object types
    for (int id : m_data.ids)
    {
        if (m_safeObject.getPlane(id))
        {
            hasPlanes = true;
        }
        else if (m_safeObject.getLine(id) || m_safeObject.getPoint(id) || m_safeObject.getCircle(id))
        {
            hasObjects = true;
        }
        else
        {
            throw GeometryException(ErrorType::InvalidObjectID, "No object with this ID.");
        }
    }
    // Cannot delete planes and objects together
    if (hasPlanes && hasObjects)
    {
        throw GeometryException(ErrorType::InvalidDeleteSelection, "Cannot delete planes and objects together.");
    }
    // Delete planes
    if (hasPlanes)
    {
        // Check that no selected plane is active
        for (int id : m_data.ids)
        {
            if (m_safeObject.isActivePlane() && m_safeObject.getActivePlaneId() == id)
            {
                throw GeometryException(ErrorType::CannotDeleteActivePlane, "Cannot delete an active plane.");
            }
        }
        // Delete all selected planes
        for (int id : m_data.ids)
        {
            m_safeObject.deletePlane(id);
        }
        return;
    }
    // Check active plane
    if (!m_safeObject.isActivePlane())
    {
        throw GeometryException(ErrorType::NoActivePlane, "No active plane, cannot delete that object.");
    }

    int activePlaneId = m_safeObject.getActivePlaneId();

    // Check object ownership
    for (int id : m_data.ids)
    {
        int planeId = 0;

        if (m_safeObject.getLine(id))
        {
            planeId = m_safeObject.getPlaneIdLines(id);
        }
        else if (m_safeObject.getPoint(id))
        {
            planeId = m_safeObject.getPlaneIdPoints(id);
        }
        else if (m_safeObject.getCircle(id))
        {
            planeId = m_safeObject.getPlaneIdCircles(id);
        }

        if (planeId != activePlaneId)
        {
            throw GeometryException(ErrorType::ObjectNotOnActivePlane, "The object does not belong to the active plane.");
        }
    }
    // Delete all selected objects
    for (int id : m_data.ids)
    {
        if (m_safeObject.getLine(id))
        {
            m_safeObject.deleteLine(id);
        }
        else if (m_safeObject.getPoint(id))
        {
            m_safeObject.deletePoint(id);
        }
        else if (m_safeObject.getCircle(id))
        {
            m_safeObject.deleteCircle(id);
        }
    }
}