#pragma once

#include <unordered_map>
#include <memory>

class Plane3D;
class Line;
class SafeObject
{
private:
    std::unordered_map<int, std::unique_ptr<Plane3D>> m_planes;
    
    std::unordered_map<int, std::unique_ptr<Line>> m_lines;
   
    int m_nextId = 1;

public:
    int addPlane(std::unique_ptr<Plane3D> plane);
    int addLine(std::unique_ptr<Line> line);
    Plane3D* getPlane(int id);
    Line* getLine(int id);

    ~SafeObject();
};

