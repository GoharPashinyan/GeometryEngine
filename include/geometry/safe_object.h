#pragma once

#include <unordered_map>
#include <memory>
#include <vector>

#include "geometry/kernel/plane.h"
#include "geometry/kernel/line.h"
#include "geometry/kernel/point.h"
#include "geometry/kernel/circle.h"
#include "geometry/kernel/solid_body.h"

class SafeObject
{
private:
    std::unordered_map<int, std::unique_ptr<Plane3D>> m_planes; // map where I store the pointers to the objects in planeId
    std::unordered_map<int, std::vector<int>> m_planeObjects; // map where I store the ids of the objects in planeId

    std::unordered_map<int, std::unique_ptr<Line>> m_lines;  // map where I store the pointers of the objects in lineId
    std::unordered_map<int, int> m_lineObjects; // map where I store the id of the plane in lineId

    std::unordered_map<int, std::unique_ptr<Point>> m_points; //map where I store the pointers of the objects in pointId
    std::unordered_map<int, int> m_pointObjects; //map where I store the Id of the plane in pointId

    std::unordered_map<int, std::unique_ptr<Circle>> m_circles; //map where I store the pointers of the objects in CircleId
    std::unordered_map<int, int> m_circleObjects; //map where I store the Id of the plane in circleId
    
    std::unordered_map<int, std::unique_ptr<SolidBody>> m_solids; //map where I store the pointers of the objects in solidId
    std::unordered_map<int, int> m_solidObjects;    //map where I store the Id of the plane in SolidBody
    
    int m_nextId = 1; // all objects Id
    int m_activePlaneId = 0;

public:
    SafeObject();

    int addPlane(std::unique_ptr<Plane3D>); 
    int addLine(std::unique_ptr<Line>, int);
    int addPoint(std::unique_ptr<Point>, int);
    int addCircle(std::unique_ptr<Circle>, int);
    int addSolid(std::unique_ptr<SolidBody>, int);
    // returns the Id that is in (m_lineObject, m_pointObjects, m_circleObjects)
    int getPlaneIdLines(int id);
    int getPlaneIdPoints(int id);
    int getPlaneIdCircles(int id);

    //returns a pointer in the objects
    Plane3D* getPlane(int id);
    Line* getLine(int id);
    Point* getPoint(int id);
    Circle* getCircle(int id);
    SolidBody* getSolid(int id);
    
    //functions required for active plane
    void setActivePlane(int planeId);
    void deactivatePlane();
    bool isActivePlane() const;
    int getActivePlaneId() const;

    std::vector<int> getPlaneLineIds(int planeId) const; //returns all Line IDs found in plane ID
    std::vector<int> getPlaneCircleIds(int planeId) const; //returns all Circle IDs found in plane ID
    std::vector<int> getPlanePointIds(int planeId) const;  //returns all Point IDs found in plane ID

    // functions required for delete plane
    void deletePlane(int id);
    void deleteLine(int id);
    void deletePoint(int id);
    void deleteCircle(int id);

    ~SafeObject();
};

