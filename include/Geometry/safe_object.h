#pragma once

#include <unordered_map>
#include <vector>
#include <memory>

class Plane3D;
class Line;
class SafeObject
{
private:
    std::unordered_map<int, std::unique_ptr<Plane3D>> m_planes; // map որտեղ պահում եմ planeId-ում գտնվող օբյեկտների ցուցիչները
    std::unordered_map<int, std::vector<int>> m_planeObjects; // map որտեղ պահում եմ planeId-ում գտնվող օբյեկտների id-ները

    std::unordered_map<int, std::unique_ptr<Line>> m_lines;  // map որտեղ պահում եմ lineId-ում գտնվող օբյեկտների ցուցիչները
    std::unordered_map<int, int> m_lineObjects; // map որտեղ պահում եմ lineId-ում գտնվող plane-ի id-ն
    int m_nextId = 1;

public:
    int addPlane(std::unique_ptr<Plane3D> plane);
    int addLine(std::unique_ptr<Line> line, int planeId);
    Plane3D* getPlane(int id);
    Line* getLine(int id);

    ~SafeObject();
};

