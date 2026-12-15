#include "exception/geometry_exception.h"
#include <iostream>

GeometryException::GeometryException(ErrorType type, const std::string& message):m_type(type), std::runtime_error(message){}

ErrorType GeometryException::getErrorType() const
{
    return m_type;
}

std::string errorTypeToString(ErrorType type)
{
    switch (type) {
        case ErrorType::InvalidPlaneParameters:
            return "InvalidPlaneParameters";

        case ErrorType::InvalidLineParameters:
            return "InvalidLineParameters";

        case ErrorType::NoActivePlane:
            return "NoActivePlane";

        case ErrorType::InvalidPlaneID:
            return "InvalidPlaneID";

        case ErrorType::LineNotOnPlane:
            return "LineNotOnPlane";

        case ErrorType::PointNotOnPlane:
            return "PointNotOnPlane";

        case ErrorType::InvalidRequestFormat:
            return "InvalidRequestFormat";

        case ErrorType::PlaneAlreadyActive:
            return "PlaneAlreadyActive";

        default:
            return "UnknownError";
    }
}