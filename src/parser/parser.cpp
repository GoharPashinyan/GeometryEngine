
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
    if (!request.is_object())
        throw std::invalid_argument(
            "Request must be an object."
        );

    if (!request.contains("data") ||
        !request.at("data").is_object())
    {
        throw std::invalid_argument(
            "data must be an object."
        );
    }

    const auto& data = request.at("data");

    if (!data.contains("length") ||
        !data.at("length").is_number())
    {
        throw std::invalid_argument(
            "length must be a number."
        );
    }

    double length = data.at("length").get<double>();

    if (length <= 0)
        throw std::invalid_argument(
            "length must be greater than zero."
        );

    return {
        parsePoint(data, "point"),
        parsePoint(data, "xPosition"),
        parsePoint(data, "yPosition"),
        parsePoint(data, "zPosition"),
        length
    };
}

Parser::LineData Parser::parseLine(
    const nlohmann::json& request)
{
    if (!request.is_object())
        throw std::invalid_argument(
            "Request must be an object."
        );

    if (!request.contains("data") ||
        !request.at("data").is_object())
    {
        throw std::invalid_argument(
            "data must be an object."
        );
    }

    const auto& data = request.at("data");

    if (!data.contains("planeId") ||
        !data.at("planeId").is_number_integer())
    {
        throw std::invalid_argument(
            "planeId must be an integer."
        );
    }

    int planeId = data.at("planeId").get<int>();

    if (planeId <= 0)
        throw std::invalid_argument(
            "planeId must be greater than zero."
        );

    return {
        planeId,
        parsePoint(data, "point1"),
        parsePoint(data, "point2")
    };
}
