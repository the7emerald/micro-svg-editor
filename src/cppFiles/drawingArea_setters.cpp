#include "drawingArea.h"

#include "rect.h"
#include "text.h"

void DrawingArea::updateFill(std::string fill)
{
    if (isValidSelection())
    {
        before = (objects[selectedIndex])->getXML();
        objects[selectedIndex]->setFill(fill);
        changesStack.addChange(before, (objects[selectedIndex])->getXML(), selectedIndex, ChangeType::Edit, objects[selectedIndex]->getShapeType());
        repaint();
    }
}

void DrawingArea::updateStroke(std::string stroke)
{
    if (isValidSelection())
    {
        before = (objects[selectedIndex])->getXML();
        objects[selectedIndex]->setStroke(stroke);
        changesStack.addChange(before, (objects[selectedIndex])->getXML(), selectedIndex, ChangeType::Edit, objects[selectedIndex]->getShapeType());
        repaint();
    }
}

void DrawingArea::updateStrokeWidth(double strokeWidth)
{
    if (isValidSelection())
    {
        before = (objects[selectedIndex])->getXML();
        objects[selectedIndex]->setStrokeWidth(strokeWidth);
        changesStack.addChange(before, (objects[selectedIndex])->getXML(), selectedIndex, ChangeType::Edit, objects[selectedIndex]->getShapeType());
        repaint();
    }
}

void DrawingArea::updateFontSize(double fontSize)
{
    if (isValidSelection())
    {
        if (objects[selectedIndex]->getShapeType() == ShapeType::Text)
        {
            before = (objects[selectedIndex])->getXML();
            Text *myText = dynamic_cast<Text *>(objects[selectedIndex].get());
            myText->setFontSize(fontSize);
            changesStack.addChange(before, (objects[selectedIndex])->getXML(), selectedIndex, ChangeType::Edit, objects[selectedIndex]->getShapeType());
            repaint();
        }
    }
}

void DrawingArea::updateText(std::string text)
{
    if (isValidSelection())
    {
        if (objects[selectedIndex]->getShapeType() == ShapeType::Text)
        {
            before = (objects[selectedIndex])->getXML();
            Text *myText = dynamic_cast<Text *>(objects[selectedIndex].get());
            myText->setText(text);
            changesStack.addChange(before, (objects[selectedIndex])->getXML(), selectedIndex, ChangeType::Edit, objects[selectedIndex]->getShapeType());
            repaint();
        }
    }
}

void DrawingArea::updateRx(double rx)
{
    if (isValidSelection())
    {
        if (objects[selectedIndex]->getShapeType() == ShapeType::Rect)
        {
            before = (objects[selectedIndex])->getXML();
            Rect *myRect = dynamic_cast<Rect *>(objects[selectedIndex].get());
            myRect->setRx(rx);
            changesStack.addChange(before, (objects[selectedIndex])->getXML(), selectedIndex, ChangeType::Edit, objects[selectedIndex]->getShapeType());
            repaint();
        }
    }
}

void DrawingArea::updateRy(double ry)
{
    if (isValidSelection())
    {
        if (objects[selectedIndex]->getShapeType() == ShapeType::Rect)
        {
            before = (objects[selectedIndex])->getXML();
            Rect *myRect = dynamic_cast<Rect *>(objects[selectedIndex].get());
            myRect->setRy(ry);
            changesStack.addChange(before, (objects[selectedIndex])->getXML(), selectedIndex, ChangeType::Edit, objects[selectedIndex]->getShapeType());
            repaint();
        }
    }
}
