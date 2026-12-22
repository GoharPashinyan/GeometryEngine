#include "exception/geometry_exception.h"
#include <iostream>

GeometryException::GeometryException(ErrorType type, const std::string& message): std::runtime_error(message), m_type(type){}

ErrorType GeometryException::getErrorType() const
{
    return m_type;
}

std::string errorTypeToString(ErrorType type)
{
    switch (type)
    {
        case ErrorType::InvalidPlaneParameters:
            return "InvalidPlaneParameters";

        case ErrorType::InvalidLineParameters:
            return "InvalidLineParameters";

        case ErrorType::NoActivePlane:
            return "NoActivePlane";

        case ErrorType::InvalidPlaneID:
            return "InvalidPlaneID";

        case ErrorType::InvalidLineID:
            return "InvalidLineID";

        case ErrorType::InvalidPointID:
            return "InvalidPointID";

        case ErrorType::LineNotOnPlane:
            return "LineNotOnPlane";

        case ErrorType::PointNotOnPlane:
            return "PointNotOnPlane";

        case ErrorType::InvalidRequestFormat:
            return "InvalidRequestFormat";

        case ErrorType::PlaneAlreadyActive:
            return "PlaneAlreadyActive";

        case ErrorType::OtherActivePlane:
            return "OtherActivePlane";

        case ErrorType::InvalidCircleParameters:
            return "InvalidCircleParameters";

        case ErrorType::CircleNotOnPlane:
            return "CircleNotOnPlane";

        case ErrorType::InvalidCircleID:
            return "InvalidCircleID";

        case ErrorType::LengthisOutside:
            return "LengthisOutside";

        case ErrorType::CircleNotOnActivePlane:
            return "CircleNotOnActivePlane";

        case ErrorType::InvalidObjectID:
            return "InvalidObjectID";

        case ErrorType::InvalidDeleteSelection:
            return "InvalidDeleteSelection";

        case ErrorType::ObjectNotOnActivePlane:
            return "ObjectNotOnActivePlane";

        case ErrorType::CannotDeleteActivePlane:
            return "CannotDeleteActivePlane";

        case ErrorType::CircleNormalInvalid:
            return "CircleNormalInvalid";
            
        default:
            return "UnknownError";
    }
}