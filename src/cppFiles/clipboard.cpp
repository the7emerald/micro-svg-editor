#include "clipboard.h"
#include <iostream>

ClipBoard::ClipBoard()
{
    clearClip();
}

void ClipBoard::cutClip(std::string xml)
{
    this->type = ClipType::CUT;
    this->xml = xml;
}

void ClipBoard::copyClip(std::string xml)
{
    std::cout<<"Copied to clipboard: "<<xml<<std::endl;
    this->type = ClipType::COPY;
    this->xml = xml;
}

std::string ClipBoard::pasteClip()
{
    if(this->type == ClipType::NONE)
        return "";
    else
        return this->xml;
}

void ClipBoard::clearClip()
{
    this->type = ClipType::NONE;
    this->xml = "";
}