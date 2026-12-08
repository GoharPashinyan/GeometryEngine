#include "Geometry/plane.h"
#include "Geometry/line.h"
#include "Geometry/safe_object.h"
#include <utility>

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

SafeObject::~SafeObject() = default;