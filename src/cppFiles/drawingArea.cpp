#include "drawingArea.h"

#include <sstream>
#include <algorithm>

#include <QPainter>
#include <QWidget>

#include "parser.h"

DrawingArea::DrawingArea(QWidget *parent) : QWidget(parent) // constructor
{
    clipBoard = std::make_unique<ClipBoard>();
    changesStack.clearStacks();
    this->hide();
    repaint();
}

void DrawingArea::newCanvas() // create a new canvas with NEW_SIZE dimensions
{
    objects.clear();
    deselect();
    size = NEW_SIZE;
    this->setFixedSize(size.first, size.second);
    changesStack.clearStacks();
    this->show();
    repaint();
}

void DrawingArea::deselect() // deselct everything on the canvas
{
    selectedIndex = -1;
    isMouseDown = false;
    creatingShapeEnum = ShapeType::Unknown;
    currentAction = CurrentAction::None;
    emit shapeSelected(false);
    emit rectSelected(false);
    emit textSelected(false);
    repaint();
}

bool DrawingArea::isValidSelection() { return (selectedIndex != -1 && selectedIndex < objects.size()); } //check if an objecti is selected

void DrawingArea::updateCreatingShape(ShapeType shape) { creatingShapeEnum = shape; } //update the current creating shape

void DrawingArea::paintEvent(QPaintEvent *) // render the canvas
{
    QPainter painter(this);                        // initalize the painter
    painter.setRenderHint(QPainter::Antialiasing); // antialiasing leads to smoother curves
    for (auto &obj : objects)
    {
        obj->draw(painter);
    }
    if (isValidSelection())
        objects[selectedIndex]->paintBoundingBox(painter);
}

void DrawingArea::updateFilePath(std::string file) // update the canvas with the file at the given path
{
    objects.clear();
    deselect();
    if (file.empty())
    {
        this->hide();
        return;
    }
    objects = parseSVG(file, size);              // get the circle objects
    this->setFixedSize(size.first, size.second); // give the drawing area some size
    changesStack.clearStacks();
    this->show();
    repaint();
}

std::string DrawingArea::getXML()
{
    std::ostringstream buff;
    buff << "<svg width=\"" << size.first << "\" height=\"" << size.second << "\" xmlns=\"http://www.w3.org/2000/svg\">\n";
    for (auto &obj : objects)
    {
        buff << obj->getXML();
        buff << "\n";
    }
    buff << "</svg>\n";
    return buff.str();
}
