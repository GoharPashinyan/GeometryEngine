#include "geometry/kernel/plane.h"
#include "geometry/kernel/line.h"
#include "geometry/safe_object.h"
#include "geometry/kernel/point.h"
#include <utility>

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

// Plane3D* PlaneEngine::activePlane(int id)
// {
//     getPlane(id);
// }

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

//Circle functions


SafeObject::~SafeObject() = default;