#include "svg.h"

#include "shapeEnums.h"

SVG::SVG(std::string xml, int layer) //setup the svg tag
{
    init(xml, layer,ShapeType::SVG);
}

bool SVG::setPropValuePair(std::string propName, std::string propValue) //parse the width and hieght of the canvas
{
    if (propName == "width")
        setWidth(std::stod(propValue));
    else if (propName == "height")
        setHeight(std::stod(propValue));
    else
        return false;
    return true;
}

void SVG::setHeight(double h) { this->h = h; }
void SVG::setWidth(double w) { this->w = w; } 
std::pair<double, double> SVG::getSize() const { return std::pair<double, double>{w, h}; } //return canvas size
