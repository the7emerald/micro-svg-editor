#ifndef SHAPEENUMS_H
#define SHAPEENUMS_H

#include <string>

enum class ShapeType
{
    Circle,
    Rect,
    Path,
    Polygon,
    Text,
    Line,
    Polyline,
    SVG,
    Unknown
};

ShapeType getShapeType(const std::string &shape);
std::string getShapeTag(const ShapeType &shape);

#endif
