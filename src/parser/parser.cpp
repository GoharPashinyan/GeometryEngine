#include <algorithm>
#include <limits>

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
        throw GeometryException(ErrorType::InvalidRequestFormat, "Plane Create requires exactly 7 arguments.");
    }
    if (!request[6].is_number())
    {
        throw GeometryException(ErrorType::InvalidRequestFormat, "Length must be a number.");
    }

    double length = request[6].get<double>();

    return Parser::PlaneData(
        request[1].get<int>(),
        parsePoint(request[2]),
        parsePoint(request[3]),
        parsePoint(request[4]),
        parsePoint(request[5]),
        length
    );
}

Parser::LineData Parser::parseLine(const nlohmann::json& request)
{
    if (!request.is_array() || request.size() != 4)
    {
        throw GeometryException(ErrorType::InvalidRequestFormat, "Line Create requires exactly 4 arguments.");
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
        throw GeometryException(ErrorType::InvalidRequestFormat, "Point Create requires exactly 3 arguments.");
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

    double radius = request[3].get<double>();

    if (!std::isfinite(radius) || radius <= 0)
    {
        throw GeometryException(ErrorType::InvalidCircleParameters, "Radius must be positive.");
    }

    return {
        request[1].get<int>(),
        parsePoint(request[2]),
        radius,
        parsePoint(request[4])
    };
}

Parser::DeleteData Parser::parseDelete(const nlohmann::json& request)
{
    if (!request.is_array() )
    {
        throw GeometryException(ErrorType::InvalidRequestFormat, "Request must be an JSON array");
    }
    if(request.size() != 2)
    {
        throw GeometryException(ErrorType::InvalidRequestFormat, "Delete requires exactly 2 arguments.");
    }
    if(!request[1].is_array())
    {
        throw GeometryException(ErrorType::InvalidRequestFormat, "Object IDs must be an array.");
    }
    if(request[1].empty())
    {
        throw GeometryException(ErrorType::InvalidRequestFormat, "At least one object ID is required");
    }
 
    DeleteData data;

    for (const auto& value : request[1])
    {   
        if (!value.is_number_integer() || value <= 0)
        {
            throw GeometryException(ErrorType::InvalidRequestFormat, "Object IDs must be positive integers.");
        }
        if (value < std::numeric_limits<int>::min() || value > std::numeric_limits<int>::max())
        {
            throw GeometryException(ErrorType::InvalidRequestFormat, "Object ID is out of range.");
        }

        int id = value.get<int>();

        if (std::find(data.ids.begin(), data.ids.end(), id) != data.ids.end())
        {
            throw GeometryException(ErrorType::InvalidRequestFormat, "Duplicate IDs are not allowed.");
        }
        data.ids.push_back(id);
    }
    return data;
}