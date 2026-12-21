#pragma once
#include <nlohmann/json.hpp>
#include <vector>

#include "geometry/kernel/point.h"

class Parser
{
public:
    struct PlaneData
    {
        int id;
        Point position;
        Point x;
        Point y;
        Point z;
        double length;

        PlaneData(int id, const Point& position, const Point& x, const Point& y, const Point& z, double length)
                : id(id), position(position), x(x), y(y), z(z), length(length){}

        explicit PlaneData(int id): id(id),position(0, 0, 0), x(1, 0, 0), y(0, 1, 0), z(0, 0, 1), length(0) {}
    };

    struct CircleData
    {
        int id = 0;
        Point center;
        double radius;
        Point normal;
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

    struct DeleteData
    {
        std::vector<int> ids;
    };
    static DeleteData parseDelete(const nlohmann::json& request);
    static PlaneData parsePlane(const nlohmann::json& request);
    static LineData parseLine(const nlohmann::json& request);
    static Point parsePoint(const nlohmann::json& request);
    static PointData parsePointData(const nlohmann::json& request);
    static CircleData parseCircle(const nlohmann::json& request);
};
