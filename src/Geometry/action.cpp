// #include "Geometry/action.h"

// Action::Action(unordered_set<T> actions): m_actions(actions) {id++;}
#include "Geometry/plane.h"
#include "Geometry/action.h"
#include <utility>

int Action::addPlane(std::unique_ptr<Plane3D> plane)
{
    int id = m_nextId++;

    m_planes[id] = std::move(plane);

    return id;
}

Plane3D* Action::getPlane(int id)
{
    auto it = m_planes.find(id);

    if (it == m_planes.end())
        return nullptr;

    return it->second.get();
}