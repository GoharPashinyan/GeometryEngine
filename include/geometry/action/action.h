#pragma once

class Action
{
public:
    virtual ~Action() = default;
    virtual int execute() = 0;
};