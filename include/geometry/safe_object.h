#pragma once

#include <unordered_map>
#include <memory>
#include <vector>

#include "geometry/kernel/plane.h"
#include "geometry/kernel/line.h"
#include "geometry/kernel/point.h"
#include "geometry/kernel/circle.h"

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

    std::unordered_map<int, std::unique_ptr<Circle>> m_circles;
    std::unordered_map<int, int> m_circleObjects;
    
    int m_nextId = 1;
    int m_activePlaneId = 0;

public:
    SafeObject();

    int addPlane(std::unique_ptr<Plane3D>);
    int addLine(std::unique_ptr<Line>, int);
    int addPoint(std::unique_ptr<Point>, int);
    int addCircle(std::unique_ptr<Circle>, int);
    int getPlaneIdLines(int);// վերադարձնում է էն Id -ն որը գտնվում է m_lineObjectի մեջ
    int getPlaneIdPoints(int id);
    int getPlaneIdCircles(int id);

    Plane3D* getPlane(int);
    Line* getLine(int);
    Point* getPoint(int);
    Circle* getCircle(int id);
    ~SafeObject();

    void setActivePlane(int planeId);
    void deactivatePlane();

    bool isActivePlane() const;
    int getActivePlaneId() const;

    std::vector<int> getPlaneLineIds(int planeId) const; //returns all Line IDs found in plane ID
    std::vector<int> getPlaneCircleIds(int planeId) const; //returns all Circle IDs found in plane ID
    std::vector<int> getPlanePointIds(int planeId) const;  //returns all Point IDs found in plane ID
};

