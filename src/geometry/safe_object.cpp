#include <utility>
#include <algorithm>

#include "geometry/safe_object.h"
#include "exception/geometry_exception.h"

SafeObject::SafeObject() = default;

//Plane function
int SafeObject::addPlane(std::unique_ptr<Plane3D> plane)
{
    int id = m_nextId++;
    m_planes[id] = std::move(plane);
    return id;
}

Plane3D* SafeObject::getPlane(int id)
{
    auto it = m_planes.find(id);
    if (it == m_planes.end())
        return nullptr;

    return it->second.get();
}

void SafeObject::setActivePlane(int planeId)
{
    if (isActivePlane())
    {
        throw GeometryException(ErrorType::PlaneAlreadyActive, "Another plane is already active");
    }
    if (getPlane(planeId) == nullptr)
    {
        throw GeometryException(ErrorType::InvalidPlaneID, "No plane with this ID");
    }
    m_activePlaneId = planeId;
}

bool SafeObject::isActivePlane() const
{
    return m_activePlaneId != 0;
}
void SafeObject::deactivatePlane()
{
    m_activePlaneId = 0;
}
int SafeObject::getActivePlaneId() const
{
    if (!isActivePlane())
    {
        throw GeometryException(ErrorType::NoActivePlane, "No active plane.");
    }
    return m_activePlaneId;
}

void SafeObject::deletePlane(int id)
{
    for (int lineId : getPlaneLineIds(id))
    {
        deleteLine(lineId);
    }
    for (int pointId : getPlanePointIds(id))
    {
        deletePoint(pointId);
    }
    for (int circleId : getPlaneCircleIds(id))
    {
        deleteCircle(circleId);
    }

    m_planeObjects.erase(id);
    m_planes.erase(id);
}

//Line function
int SafeObject::addLine(std::unique_ptr<Line> line, int planeId)
{
    int id = m_nextId++;

    m_lines[id] = std::move(line);
    m_lineObjects[id] = planeId; // add to the lineId that belongs to the planeId
    m_planeObjects[planeId].push_back(id); // is added to the planeId to which the lineIds belong

    return id;
}

Line* SafeObject::getLine(int id)
{
    auto it = m_lines.find(id);
    if (it == m_lines.end())
        return nullptr;

    return it->second.get();
}

int SafeObject::getPlaneIdLines(int id)
{
    auto it = m_lineObjects.find(id);
    if(it == m_lineObjects.end())
        return 0;

    return it->second;
}

std::vector<int> SafeObject::getPlaneLineIds(int planeId) const
{
    std::vector<int> ids;
    for (auto it : m_lineObjects)
    {
        if (it.second == planeId)
            ids.push_back(it.first);
    }

    return ids;
}

void SafeObject::deleteLine(int id)
{
    int planeId = getPlaneIdLines(id);

    m_lines.erase(id);
    m_lineObjects.erase(id);

    auto& ids = m_planeObjects.at(planeId);
    ids.erase(std::remove(ids.begin(), ids.end(), id), ids.end());
}



//Point functions
int SafeObject::addPoint(std::unique_ptr<Point> point, int planeId)
{
    int id = m_nextId++;

    m_points[id] = std::move(point);
    m_pointObjects[id] = planeId; // add to the pointId that belongs to the planeId
    m_planeObjects[planeId].push_back(id); // is added to the planeId to which the pointIds belong

    return id;
}

Point* SafeObject::getPoint(int id)
{
    auto it = m_points.find(id);
    if (it == m_points.end())
        return nullptr;

    return it->second.get();
}

int SafeObject::getPlaneIdPoints(int id)
{
    auto it = m_pointObjects.find(id);
    if(it == m_pointObjects.end())
        return 0;
    return it->second;
}

std::vector<int> SafeObject::getPlanePointIds(int planeId) const
{
    std::vector<int> ids;
    for (auto it : m_pointObjects)
    {
        if (it.second == planeId)
            ids.push_back(it.first);
    }

    return ids;
}

void SafeObject::deletePoint(int id)
{
    int planeId = getPlaneIdPoints(id);

    m_points.erase(id);
    m_pointObjects.erase(id);

    auto& ids = m_planeObjects.at(planeId);

    ids.erase(std::remove(ids.begin(), ids.end(), id), ids.end());
}

// Circle functions
int SafeObject::addCircle(std::unique_ptr<Circle> circle, int planeId)
{
    int id = m_nextId++;

    m_circles[id] = std::move(circle);
    m_circleObjects[id] = planeId;
    m_planeObjects[planeId].push_back(id);

    return id;
}

Circle* SafeObject::getCircle(int id)
{
    auto it = m_circles.find(id);
    if (it == m_circles.end())
        return nullptr;

    return it->second.get();
}

int SafeObject::getPlaneIdCircles(int id)
{
    auto it = m_circleObjects.find(id);
    if (it == m_circleObjects.end())
        return 0;

    return it->second;
}

std::vector<int> SafeObject::getPlaneCircleIds(int planeId) const
{
    std::vector<int> ids;

    for (auto it : m_circleObjects)
    {
        if (it.second == planeId)
            ids.push_back(it.first);
    }

    return ids;
}


void SafeObject::deleteCircle(int id)
{
    int planeId = getPlaneIdCircles(id);

    m_circles.erase(id);
    m_circleObjects.erase(id);

    auto& ids = m_planeObjects.at(planeId);

    ids.erase(std::remove(ids.begin(), ids.end(), id), ids.end());
}

//extrude 
int SafeObject::addSolid(std::unique_ptr<SolidBody> solid, int planeId)
{
    int id = m_nextId++;

    m_solids[id] = std::move(solid);
    m_solidObjects[id] = planeId; // add to the solidId that belongs to the planeId
    m_planeObjects[planeId].push_back(id); // is added to the planeId to which the solidIds belong

    return id;
}
SolidBody* SafeObject::getSolid(int id)
{
    auto it = m_solids.find(id);

    if (it == m_solids.end())
        return nullptr;

    return it->second.get();
}
SafeObject::~SafeObject() = default;