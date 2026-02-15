#include "shapeEnums.h"

// given a string, return the corresponding ShapeType enum value
// mapping of strings to ShapeType enum values
ShapeType getShapeType(const std::string &shape)
{
    if (shape == "circle")
        return ShapeType::Circle;
    if (shape == "rect")
        return ShapeType::Rect;
    if (shape == "rrect")
        return ShapeType::RoundedRect;
    if (shape == "path")
        return ShapeType::Path;
    if (shape == "polygon")
        return ShapeType::Polygon;
    if (shape == "text")
        return ShapeType::Text;
    if (shape == "line")
        return ShapeType::Line;
    if (shape == "polyline")
        return ShapeType::Polyline;
    if (shape == "svg")
        return ShapeType::SVG;
    return ShapeType::Unknown;
}

std::string getShape(const ShapeType &shape){
    if(shape==ShapeType::RoundedRect)
        return "rrect";
    return getShapeTag(shape);
}

// maps enum values back to strings
std::string getShapeTag(const ShapeType &shape)
{
    if (shape == ShapeType::Circle)
        return "circle";
    if (shape == ShapeType::Rect)
        return "rect";
    if (shape == ShapeType::RoundedRect)
        return "rect";
    if (shape == ShapeType::Path)
        return "path";
    if (shape == ShapeType::Polygon)
        return "polygon";
    if (shape == ShapeType::Text)
        return "text";
    if (shape == ShapeType::Line)
        return "line";
    if (shape == ShapeType::Polyline)
        return "polyline";
    if (shape == ShapeType::SVG)
        return "svg";
    return "";
}