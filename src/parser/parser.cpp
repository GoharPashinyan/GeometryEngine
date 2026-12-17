#include "parser/parser.h"
#include "exception/geometry_exception.h"

Point Parser::parsePoint(const nlohmann::json& request)
{
    if (!request.is_array() || request.size() != 3)
    {
        throw GeometryException(ErrorType::InvalidRequestFormat,"Point must contain exactly 3 coordinates.");
    }

    for (const auto& coordinate : request)
    {
        if (!coordinate.is_number())
        {
            throw GeometryException(ErrorType::InvalidRequestFormat, "Point coordinates must be numbers.");
        }
    }
    return Point(
        request[0].get<double>(),
        request[1].get<double>(),
        request[2].get<double>()
    );
}

Parser::PlaneData Parser::parsePlane(const nlohmann::json& request)
{
    if (!request.is_array() || request.size() != 7)
    {
        throw GeometryException(
            ErrorType::InvalidRequestFormat,
            "Plane Create requires exactly 7 arguments.");
    }

    if (!request[6].is_number())
    {
        throw GeometryException(
            ErrorType::InvalidRequestFormat,
            "Length must be a number.");
    }

    double length = request[6].get<double>();

    return {
        0,
        parsePoint(request[2]),
        parsePoint(request[3]),
        parsePoint(request[4]),
        parsePoint(request[5]),
        length
    };
}

Parser::LineData Parser::parseLine(const nlohmann::json& request)
{
    if (!request.is_array() || request.size() != 4)
    {
        throw GeometryException(
            ErrorType::InvalidRequestFormat,
            "Line Create requires exactly 4 arguments.");
    }

    return {
        0,
        parsePoint(request[2]),
        parsePoint(request[3])
    };
}
Parser::PointData Parser::parsePointData(const nlohmann::json& request)
{
    if (!request.is_array() || request.size() != 3)
    {
        throw GeometryException(
            ErrorType::InvalidRequestFormat,
            "Point Create requires exactly 3 arguments."
        );
    }

    Point point = parsePoint(request[2]);

    return {
        request[1].get<int>(),
        point.getX(),
        point.getY(),
        point.getZ()
    };
}

Parser::CircleData Parser::parseCircle(const nlohmann::json& request)
{
    if (!request.is_array() || request.size() != 5)
    {
        throw GeometryException(ErrorType::InvalidRequestFormat, "Circle Create requires exactly 5 arguments.");
    }

    if (!request[3].is_number())
    {
        throw GeometryException(ErrorType::InvalidRequestFormat, "Radius must be a number.");
    }

    return {
        request[1].get<int>(),
        parsePoint(request[2]),
        request[3].get<double>(),
        parsePoint(request[4])
    };
}