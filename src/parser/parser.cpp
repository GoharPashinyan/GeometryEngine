
#include "parser/parser.h"

#include <stdexcept>

Point Parser::parsePoint(const nlohmann::json& data)
{
    if (!data.is_array() || data.size() != 3)
    {
        throw std::invalid_argument(
            "Point must contain exactly 3 coordinates."
        );
    }

    for (const auto& coordinate : data)
    {
        if (!coordinate.is_number())
        {
            throw std::invalid_argument(
                "Point coordinates must be numbers."
            );
        }
    }

    return Point(
        data[0].get<double>(),
        data[1].get<double>(),
        data[2].get<double>()
    );
}

Parser::PlaneData Parser::parsePlane(
    const nlohmann::json& request)
{
    if (!request.is_array())
    {
        throw std::invalid_argument(
            "Request must be an array."
        );
    }

    if (request.size() != 7)
    {
        throw std::invalid_argument(
            "Plane Create requires exactly 7 arguments."
        );
    }

    if (!request[6].is_number())
    {
        throw std::invalid_argument(
            "Length must be a number."
        );
    }

    double length = request[6].get<double>();

    if (length <= 0)
    {
        throw std::invalid_argument(
            "Length must be greater than zero."
        );
    }

    return {
        parsePoint(request[2]),
        parsePoint(request[3]),
        parsePoint(request[4]),
        parsePoint(request[5]),
        length
    };
}

Parser::LineData Parser::parseLine(
    const nlohmann::json& request)
{
    if (!request.is_array())
    {
        throw std::invalid_argument(
            "Request must be an array."
        );
    }

    if (request.size() != 5)
    {
        throw std::invalid_argument(
            "Line Create requires exactly 5 arguments."
        );
    }

    if (!request[2].is_number_integer())
    {
        throw std::invalid_argument(
            "Plane ID must be an integer."
        );
    }

    int planeId = request[2].get<int>();

    if (planeId <= 0)
    {
        throw std::invalid_argument(
            "Plane ID must be greater than zero."
        );
    }

    return {
        planeId,
        parsePoint(request[3]),
        parsePoint(request[4])
    };
}
