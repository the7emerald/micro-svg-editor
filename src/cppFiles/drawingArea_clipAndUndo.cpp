#include "drawingArea.h"

#include <sstream>
#include <algorithm>

#include "circle.h"
#include "rect.h"
#include "line.h"
#include "text.h"
#include "polyline.h"
#include "polygon.h"

//given a change type -- revert back the object at the given index to the given state (xml) and repaint the canvas 
void DrawingArea::undoRedoChanges(std::tuple<int, std::string, ChangeType, ShapeType> change)
{
    if (std::get<2>(change) == ChangeType::None)
        return;
    deselect();
    if (std::get<2>(change) == ChangeType::Delete)
    {
        objects.erase(objects.begin() + std::get<0>(change));
        repaint();
        return;
    }

    std::string toStrip = std::get<1>(change);
    auto pos = toStrip.find(' ');
    toStrip.erase(0, pos + 1);

    if (std::get<2>(change) == ChangeType::Create)
    {
        ShapeType shape = std::get<3>(change);
        if (shape == ShapeType::Circle)
            objects.push_back(std::make_unique<Circle>(toStrip, objects.size()));
        else if (shape == ShapeType::Rect)
            objects.push_back(std::make_unique<Rect>(toStrip, objects.size()));
        else if (shape == ShapeType::RoundedRect)
            objects.push_back(std::make_unique<Rect>(toStrip, objects.size()));
        else if (shape == ShapeType::Line)
            objects.push_back(std::make_unique<Line>(toStrip, objects.size()));
        else if (shape == ShapeType::Polyline)
            objects.push_back(std::make_unique<Polyline>(toStrip, objects.size()));
        else if (shape == ShapeType::Polygon)
            objects.push_back(std::make_unique<Polygon>(toStrip, objects.size()));
        else if (shape == ShapeType::Text)
        {
            std::stringstream buff(toStrip);
            std::string tag, textData;
            std::getline(buff, tag, '>');
            std::getline(buff, textData, '<');
            objects.push_back(std::make_unique<Text>(tag, textData, objects.size()));
        }
        repaint();
        return;
    }
    objects[std::get<0>(change)]->undoRedo(toStrip);
    repaint();
}

void DrawingArea::undo()
{
    undoRedoChanges(changesStack.undo());
}

void DrawingArea::redo()
{
    undoRedoChanges(changesStack.redo());
}

void DrawingArea::copyObject() //copy to clipboard
{
    if (isValidSelection())
    {
        clipBoard->copyClip(objects[selectedIndex]->getXML(), objects[selectedIndex]->getShapeType());
    }
}

void DrawingArea::cutObject() //copy to clipboard and delete from canvas
{
    if (isValidSelection())
    {
        std::string xml = objects[selectedIndex]->getXML();
        auto pos = xml.find(' ');
        std::string shape = xml.substr(1, pos - 1);
        clipBoard->cutClip(xml, objects[selectedIndex]->getShapeType());
        changesStack.addChange(xml, getShape(objects[selectedIndex]->getShapeType()), selectedIndex, ChangeType::Delete, objects[selectedIndex]->getShapeType());
        objects.erase(objects.begin() + selectedIndex);
        deselect();
        repaint();
    }
}

void DrawingArea::pasteObject() //get from clipboard and add to canvas
{
    auto clip = clipBoard->pasteClip();
    if (clip.first.empty())
        return;
    std::string xml = clip.first;
    ShapeType shapeType = clip.second;
    undoRedoChanges({objects.size(), xml, ChangeType::Create, shapeType});
    selectedIndex = objects.size() - 1;
    changesStack.addChange(getShape(shapeType), xml, selectedIndex, ChangeType::Create, objects[selectedIndex]->getShapeType());
    repaint();
}