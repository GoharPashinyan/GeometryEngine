#include "exception/geometry_exception.h"
#include <iostream>

GeometryException::GeometryException(ErrorType type, const std::string& message):m_type(type), std::runtime_error(message){}

ErrorType GeometryException::getErrorType() const
{
    return m_type;
}
