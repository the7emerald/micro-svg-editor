#include "clipboard.h"

#include "shapeEnums.h"

ClipBoard::ClipBoard()
{
    clearClip();
}

void ClipBoard::cutClip(std::string xml, ShapeType shapeType)
{
    this->type = ClipType::CUT;
    this->xml = xml; // update the clipboard with the new xml data
    this->shapeType = shapeType;
}

void ClipBoard::copyClip(std::string xml, ShapeType shapeType)
{
    this->type = ClipType::COPY;
    this->xml = xml; // update the clipboard with the new xml data
    this->shapeType = shapeType;
}

std::pair<std::string, ShapeType> ClipBoard::pasteClip()
{
    return {this->xml, this->shapeType}; // return the xml data and shape type
}

void ClipBoard::clearClip()
{
    this->type = ClipType::NONE;
    this->xml = ""; // clear the clipboard data
    this->shapeType = ShapeType::Unknown;
}