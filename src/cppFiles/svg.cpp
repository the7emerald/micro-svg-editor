#include "svg.h"

#include "shapeEnums.h"

SVG::SVG(std::string xml, int layer) //setup the svg tag
{
    init(xml, layer,ShapeType::SVG);
}

bool SVG::setPropValuePair(std::string propName, std::string propValue) //parse the width and hieght of the canvas
{
    if (propName == "width")
        setWidth(std::stold(propValue));
    else if (propName == "height")
        setHeight(std::stold(propValue));
    else
        return false;
    return true;
}

void SVG::setHeight(ld h) { this->h = h; }
void SVG::setWidth(ld w) { this->w = w; } 
std::pair<ld, ld> SVG::getSize() const { return std::pair<ld, ld>{w, h}; } //return canvas size
