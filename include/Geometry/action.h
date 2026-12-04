#pragma once

#include <unordered_map>
#include <memory>

class Plane3D;
class Action
{
private:
    std::unordered_map<int, std::unique_ptr<Plane3D>> m_planes;

    int m_nextId = 1;

public:
    int addPlane(std::unique_ptr<Plane3D> plane);

    Plane3D* getPlane(int id);

    bool removePlane(int id);
};

