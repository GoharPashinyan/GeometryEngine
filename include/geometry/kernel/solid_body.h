#pragma once

#include <vector>

#include "geometry/kernel/point.h"
#include "parser/parser.h"

class SolidBody
{
    Point m_direction;
    double m_height;
    std::vector<Parser::FaceData> m_faces;

public:
    SolidBody(const Point& direction, double height);

    void addFace(const Parser::FaceData& face);

    Parser::SolidData getData() const;
};