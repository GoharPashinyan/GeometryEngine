#pragma once

#include <stdexcept>
#include <string>

#include "exception/error_type.h"

class GeometryException : public std::runtime_error
{
    ErrorType m_type;
public:
    GeometryException(ErrorType, const std::string&);

    ErrorType getErrorType() const;

};
std::string errorTypeToString(ErrorType type);