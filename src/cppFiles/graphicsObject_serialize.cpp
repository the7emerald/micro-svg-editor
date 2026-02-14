#include "graphicsObject.h"

#include <sstream>

#include "heheTransform.h"

// get the xml tag for the style attributes
std::string GraphicsObject::getStyleXML() const
{
    std::ostringstream styleBuff;
    styleBuff << "fill=\"" << fill << "\" ";
    styleBuff << "stroke=\"" << stroke << "\" ";
    styleBuff << "stroke-width=\"" << strokeWidth << "\" ";
    styleBuff << "vector-effect=\"non-scaling-stroke\" ";
    return styleBuff.str();
}

// get the xml tag for the transform attributes
std::string GraphicsObject::getTransformXML() const
{
    std::ostringstream transBuff;
    transBuff << "transform=\"translate(" << parsedTransform->translate.x << "," << parsedTransform->translate.y << ")";
    transBuff << " scale(" << parsedTransform->scale.x << "," << parsedTransform->scale.y << ")\" ";
    return transBuff.str();
}

// get the complete xml tag for the object
std::string GraphicsObject::getXML() const
{
    std::ostringstream xmlBuff;
    xmlBuff << "<";
    xmlBuff << getPersonalXML() << " ";
    xmlBuff << "id=\"" << id << "\" ";
    xmlBuff << getStyleXML() << " ";
    xmlBuff << getTransformXML() << " ";
    xmlBuff << "/>";
    return xmlBuff.str();
}

// get the xml tag for the shape specific attributes -- override in each shape class
std::string GraphicsObject::getPersonalXML() const { return ""; }