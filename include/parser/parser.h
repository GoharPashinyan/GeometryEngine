#pragma once
#include <nlohmann/json.hpp>
#include "geometry/kernel/point.h"

class Parser
{
public:
    struct PlaneData
    {
        Point point;
        Point x;
        Point y;
        Point z;
        double length;
    };

    struct LineData
    {
        Point p1;
        Point p2;
    };

    static PlaneData parsePlane(const nlohmann::json& request);
    static LineData parseLine(const nlohmann::json& request);
    static Point parsePoint(const nlohmann::json& request);
};
