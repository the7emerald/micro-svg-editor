#include "svg.h"
#include "shapeEnums.h"

#include <iostream>

SVG::SVG(std::string xml, int layer)
{
    init(xml, layer,ShapeType::SVG);
}

bool SVG::setPropValuePair(std::string propName, std::string propValue)
{
    if (propName == "width")
        setWidth(std::stold(propValue));
    else if (propName == "height")
        setHeight(std::stold(propValue));
    else
        return false;
    return true;
}

void SVG::print() const
{
    std::cout << "Width: " << w << ", Height: " << h << std::endl;
}

void SVG::setHeight(ld h) { this->h = h; }
void SVG::setWidth(ld w) { this->w = w; }
std::pair<ld, ld> SVG::getSize() { return std::pair<ld, ld>{w, h}; }
