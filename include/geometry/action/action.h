#pragma once

#include "geometry/safe_object.h"

class Action
{
protected:
    SafeObject& m_safeObject;
    int m_operation;

public:
    Action(SafeObject& safeObject, int operation): m_safeObject(safeObject), m_operation(operation){}

    virtual void execute() = 0;
    virtual ~Action() = default;
};