#include <utility>

#include "geometry/kernel/plane.h"
#include "geometry/kernel/line.h"
#include "geometry/kernel/circle.h"
#include "geometry/safe_object.h"
#include "geometry/kernel/point.h"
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

//Line function
int SafeObject::addLine(std::unique_ptr<Line> line, int planeId)
{
    int id = m_nextId++;

    m_lines[id] = std::move(line);
    m_lineObjects[id] = planeId; // ստեղ եմ ավելացնում lineId-ին որ planeId-ին է պատկանում
    m_planeObjects[planeId].push_back(id); // ստեղ եմ ավելացնում planeId-ին որ lineId-ները պատկանում են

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


//Point functions
int SafeObject::addPoint(std::unique_ptr<Point> point, int planeId)
{
    int id = m_nextId++;

    m_points[id] = std::move(point);
    m_pointObjects[id] = planeId; // ստեղ եմ ավելացնում pointId-ին որ planeId-ին է պատկանում
    m_planeObjects[planeId].push_back(id); // ստեղ եմ ավելացնում planeId-ին որ pointId-ները պատկանում են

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

SafeObject::~SafeObject() = default;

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