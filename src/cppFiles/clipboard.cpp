#include "clipboard.h"

ClipBoard::ClipBoard()
{
    clearClip();
}

void ClipBoard::cutClip(std::string xml)
{
    this->type = ClipType::CUT;
    this->xml = xml; //update the clipboard with the new xml data
}

void ClipBoard::copyClip(std::string xml)
{
    this->type = ClipType::COPY;
    this->xml = xml; //update the clipboard with the new xml data
}

std::string ClipBoard::pasteClip()
{
    if(this->type == ClipType::NONE)
        return "";
    else
        return this->xml;   //return the xml data
}

void ClipBoard::clearClip()
{
    this->type = ClipType::NONE;
    this->xml = ""; //clear the clipboard data
}