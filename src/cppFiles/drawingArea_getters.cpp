#include "drawingArea.h"

#include "text.h"
#include "rect.h"


std::string DrawingArea::getSelectedFill()
{
    if (isValidSelection())
    {
        return objects[selectedIndex]->getFill();
    }
    return "";
}

std::string DrawingArea::getSelectedStroke()
{
    if (isValidSelection())
    {
        return objects[selectedIndex]->getStroke();
    }
    return "";
}

double DrawingArea::getSelectedStrokeWidth()
{
    if (isValidSelection())
    {
        return objects[selectedIndex]->getStrokeWidth();
    }
    return 1.0;
}

double DrawingArea::getSelectedFontSize()
{
    if (isValidSelection())
    {
        if (Text *myText = dynamic_cast<Text *>(objects[selectedIndex].get()))
            return myText->getFontSize();
    }
    return 1.0;
}

std::string DrawingArea::getSelectedText()
{
    if (isValidSelection())
    {
        if (Text *myText = dynamic_cast<Text *>(objects[selectedIndex].get()))
            return myText->getText();
    }
    return "";
}

double DrawingArea::getSelectedRx()
{
    if (isValidSelection())
    {
        if (Rect *myRect = dynamic_cast<Rect *>(objects[selectedIndex].get()))
            return myRect->getRx();
    }
    return 0.0;
}

double DrawingArea::getSelectedRy()
{
    if (isValidSelection())
    {
        if (Rect *myRect = dynamic_cast<Rect *>(objects[selectedIndex].get()))
            return myRect->getRy();
    }
    return 0.0;
}

