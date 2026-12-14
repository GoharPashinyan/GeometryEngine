#pragma once

#include <unordered_map>
#include <vector>
#include <memory>

class Plane3D;
class Line;
class Point;
class SafeObject
{
private:
    std::unordered_map<int, std::unique_ptr<Plane3D>> m_planes; // map որտեղ պահում եմ planeId-ում գտնվող օբյեկտների ցուցիչները
    std::unordered_map<int, std::vector<int>> m_planeObjects; // map որտեղ պահում եմ planeId-ում գտնվող օբյեկտների id-ները

    std::unordered_map<int, std::unique_ptr<Line>> m_lines;  // map որտեղ պահում եմ lineId-ում գտնվող օբյեկտների ցուցիչները
    std::unordered_map<int, int> m_lineObjects; // map որտեղ պահում եմ lineId-ում գտնվող plane-ի id-ն

    std::unordered_map<int, std::unique_ptr<Point>> m_points; 
    std::unordered_map<int, int> m_pointObjects;
    
    int m_nextId = 1;
    int m_activePlaneId = 0;

public:
    SafeObject();

    int addPlane(std::unique_ptr<Plane3D>);
    int addLine(std::unique_ptr<Line>, int);
    int addPoint(std::unique_ptr<Point>, int);

    Plane3D* getPlane(int);
    Line* getLine(int);
    Point* getPoint(int);
    ~SafeObject();

    void setActivePlane(int planeId);
    void deactivatePlane();

    bool isActivePlane() const;
    int getActivePlaneId() const;
};

