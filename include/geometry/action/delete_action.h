#pragma once

#include "geometry/action/action.h"
#include "geometry/safe_object.h"
#include "parser/parser.h"

class DeleteAction : public Action
{
    Parser::DeleteData& m_data;
public:
    DeleteAction(SafeObject& safeObject, Parser::DeleteData& data);

    void execute() override;   
};