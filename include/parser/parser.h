
#pragma once

#include "Geometry/point.h"
#include <nlohmann/json.hpp>
#include <string>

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
        int planeId;
        Point p1;
        Point p2;
    };

    static PlaneData parsePlane(const nlohmann::json& request);

    static LineData parseLine(const nlohmann::json& request);

private:
    static Point parsePoint(const nlohmann::json& data,
                            const std::string& field);
};
