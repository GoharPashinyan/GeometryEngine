
#include "parser/parser.h"

#include <stdexcept>

Point Parser::parsePoint(
    const nlohmann::json& data,
    const std::string& field)
{
    if (!data.contains(field))
        throw std::invalid_argument(
            "Missing field: " + field
        );

    const auto& coordinates = data.at(field);

    if (!coordinates.is_array() || coordinates.size() != 3)
        throw std::invalid_argument(
            field + " must contain exactly 3 coordinates."
        );

    for (const auto& coordinate : coordinates)
    {
        if (!coordinate.is_number())
            throw std::invalid_argument(
                field + " coordinates must be numbers."
            );
    }

    return Point(
        coordinates[0].get<double>(),
        coordinates[1].get<double>(),
        coordinates[2].get<double>()
    );
}

Parser::PlaneData Parser::parsePlane(
    const nlohmann::json& request)
{
    const auto& data = request.at("data");

    if (!data.is_object())
        throw std::invalid_argument(
            "data must be an object."
        );

    if (!data.contains("length") ||
        !data.at("length").is_number())
    {
        throw std::invalid_argument(
            "length must be a number."
        );
    }

    return {
        parsePoint(data, "point"),
        parsePoint(data, "xPosition"),
        parsePoint(data, "yPosition"),
        parsePoint(data, "zPosition"),
        data.at("length").get<double>()
    };
}

Parser::LineData Parser::parseLine(
    const nlohmann::json& request)
{
    const auto& data = request.at("data");

    if (!data.is_object())
        throw std::invalid_argument(
            "data must be an object."
        );

    if (!data.contains("planeId") ||
        !data.at("planeId").is_number_integer())
    {
        throw std::invalid_argument(
            "planeId must be an integer."
        );
    }

    return {
        data.at("planeId").get<int>(),
        parsePoint(data, "point1"),
        parsePoint(data, "point2")
    };
}
