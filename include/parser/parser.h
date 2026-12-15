#pragma once
#include <nlohmann/json.hpp>
#include "geometry/kernel/point.h"

class Parser
{
public:
    struct PlaneData
    {
        int id = 0;
        Point position;
        Point x;
        Point y;
        Point z;
        double length;
    };

    struct LineData
    {
        int id = 0;
        Point p1;
        Point p2;
    };

    struct PointData
    {
        int id = 0;
        double x;
        double y;
        double z;
    };

    static PlaneData parsePlane(const nlohmann::json& request);
    static LineData parseLine(const nlohmann::json& request);
    static Point parsePoint(const nlohmann::json& request);
    static PointData parsePointData(const nlohmann::json& request);
};
