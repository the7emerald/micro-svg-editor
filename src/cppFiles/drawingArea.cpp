#include "drawingArea.h"

#include <iostream>
#include <sstream>
#include <algorithm>

#include <QColor>
#include <QPainter>
#include <QWidget>
#include <QDebug>

#include "graphicsObject.h"
#include "clipboard.h"
#include "boundingBox.h"
#include "parser.h"
#include "circle.h"
#include "rect.h"
#include "line.h"
#include "text.h"
#include "polyline.h"
#include "polygon.h"
#include "changeStack.h"
#include "mainWindow.h"

DrawingArea::DrawingArea(MainWindow *mw) // constructor
{
    mainWindow = mw;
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
    mainWindow->toggleShapeEditTools(false);
    repaint();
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

void DrawingArea::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) // if left mouse click
    {
        // get mouse coords
        int x = event->pos().x();
        int y = event->pos().y();
        qDebug() << "Canvas clicked at:" << x << "," << y;
        if (creatingShapeEnum == ShapeType::Text) // create a text object
        {
            objects.push_back(std::make_unique<Text>(x, y, objects.size()));
            selectedIndex = objects.size() - 1;
            mainWindow->toggleShapeEditTools(true);
            repaint();
            before = "!text!";
            isMouseDown = true;
            return;
        }
        if (creatingShapeEnum != ShapeType::Unknown) // create the shape if create mode
            createShape(x, y);
        else
            selectWidget(x, y); // see which widget got clicked
        isMouseDown = true;
        mouseStartCoord = {x, y}; // record the mouse coords
        if (isValidSelection())   // if something got selected
        {
            if (currentAction != CurrentAction::Creating) // if not creating than record the before state for undo redo
                before = (objects[selectedIndex])->getXML();
            else
                before = "!" + getShape(creatingShapeEnum) + "!";
            mainWindow->toggleShapeEditTools(true); // enable the shape edit tools in the main window
        }
    }
}

void DrawingArea::mouseMoveEvent(QMouseEvent *event)
{
    if (isMouseDown)
    {
        // get mouse coords
        int x = event->pos().x();
        int y = event->pos().y();
        if (currentAction == CurrentAction::Creating && creatingShapeEnum == ShapeType::Text)
            return;
        if (currentAction == CurrentAction::Creating) // if we are creating then call create function
        {
            objects[selectedIndex]->creatingObject(x, y);
            repaint();
        }
        else if (isValidSelection() && currentAction == CurrentAction::Moving) // if valid selection and we moving
        {
            objects[selectedIndex]->moveObject(-mouseStartCoord.first + x, -mouseStartCoord.second + y); // give the delta to the move function
            mouseStartCoord = {x, y};                                                                    // update mouse coords
            repaint();
        }
        else if (isValidSelection() && currentAction == CurrentAction::Scaling) // if valid selection and we are scaling
        {
            objects[selectedIndex]->scaleObject(x, y); // send the current coords to the scale function
            mouseStartCoord = {x, y};                  // record mouse coords
            repaint();
        }
    }
}

void DrawingArea::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && isMouseDown) // on mouse release if left button and mouse was down before
    {
        isMouseDown = false;
        currentAction = CurrentAction::None;
        creatingShapeEnum = ShapeType::Unknown;
        if (isValidSelection()) // if we had something selected then record the after state and add the change to the stack for undo redo
        {
            std::string after = (objects[selectedIndex])->getXML();
            changesStack.addChange(before, after, selectedIndex);
            before = "";
        }
    }
}

void DrawingArea::createShape(int x, int y)
{
    if (creatingShapeEnum == ShapeType::Circle)
    {
        objects.push_back(std::make_unique<Circle>(x, y, objects.size()));
        selectedIndex = objects.size() - 1;
        currentAction = CurrentAction::Creating;
        repaint();
    }
    else if (creatingShapeEnum == ShapeType::Rect)
    {
        objects.push_back(std::make_unique<Rect>(x, y, objects.size()));
        selectedIndex = objects.size() - 1;
        currentAction = CurrentAction::Creating;
        repaint();
    }
    else if (creatingShapeEnum == ShapeType::RoundedRect)
    {
        objects.push_back(std::make_unique<Rect>(x, y, objects.size(), 0, 0, 50, 50));
        selectedIndex = objects.size() - 1;
        currentAction = CurrentAction::Creating;
        repaint();
    }
    else if (creatingShapeEnum == ShapeType::Line)
    {
        objects.push_back(std::make_unique<Line>(x, y, objects.size()));
        selectedIndex = objects.size() - 1;
        currentAction = CurrentAction::Creating;
        repaint();
    }
    else if (creatingShapeEnum == ShapeType::Polyline)
    {
        objects.push_back(std::make_unique<Polyline>(x, y, objects.size()));
        selectedIndex = objects.size() - 1;
        currentAction = CurrentAction::Creating;
        repaint();
    }
    else if (creatingShapeEnum == ShapeType::Polygon)
    {
        objects.push_back(std::make_unique<Polygon>(x, y, objects.size()));
        selectedIndex = objects.size() - 1;
        currentAction = CurrentAction::Creating;
        repaint();
    }
}

void DrawingArea::undoRedoChanges(std::tuple<int, std::string, std::string> change)
{
    if (std::get<0>(change) == -1)
        return;
    deselect();

    if (std::get<1>(change)[0] == '!')
    {
        objects.erase(objects.begin() + std::get<0>(change));
        repaint();
        std::cout << "Current length of objects vector: " << objects.size() << std::endl;
        return;
    }

    std::string toStrip = std::get<1>(change);
    auto pos = toStrip.find(' ');
    toStrip.erase(0, pos + 1);

    if (std::get<2>(change)[0] == '!')
    {
        std::string shape = std::get<2>(change);
        shape = shape.substr(1, shape.size() - 2);
        if (shape == "circle")
        {
            objects.push_back(std::make_unique<Circle>(toStrip, objects.size()));
        }
        else if (shape == "rect")
        {
            objects.push_back(std::make_unique<Rect>(toStrip, objects.size()));
        }
        else if (shape == "rrect")
        {
            objects.push_back(std::make_unique<Rect>(toStrip, objects.size()));
        }
        else if (shape == "line")
        {
            objects.push_back(std::make_unique<Line>(toStrip, objects.size()));
        }
        else if (shape == "polyline")
        {
            objects.push_back(std::make_unique<Polyline>(toStrip, objects.size()));
        }
        else if (shape == "polygon")
        {
            objects.push_back(std::make_unique<Polygon>(toStrip, objects.size()));
        }
        else if (shape == "text")
        {
            std::stringstream buff(toStrip);
            std::string tag, textData;
            std::getline(buff, tag, '>');
            std::getline(buff, textData, '<');
            objects.push_back(std::make_unique<Text>(tag, textData, objects.size()));
        }
        repaint();
        std::cout << "Current length of objects vector: " << objects.size() << std::endl;
        return;
    }
    objects[std::get<0>(change)]->undoRedo(toStrip);
    repaint();
}

void DrawingArea::undo()
{
    std::cout << "Current length of objects vector: " << objects.size() << std::endl;
    auto change = changesStack.undo();
    undoRedoChanges(change);
}

void DrawingArea::redo()
{
    std::cout << "Current length of objects vector: " << objects.size() << std::endl;
    auto change = changesStack.redo();
    undoRedoChanges(change);
}

bool DrawingArea::isValidSelection()
{
    return (selectedIndex != -1 && selectedIndex < objects.size());
}

void DrawingArea::selectWidget(int x, int y)
{
    if (isValidSelection()) //if already something selected then check for bbox hits
    {
        if (objects[selectedIndex]->boundingBoxUnderMouse(x, y)) //bbox hit
        {
            currentAction=CurrentAction::Scaling; //start scaling
            objects[selectedIndex]->prepareForScaling(x, y); //call the function to prepare for scaling
            return;
        }
    }
    // not valid selection or bbox hits -- check for different shape seeclions
    for (int i = objects.size() - 1; i >= 0; i--)
    {
        if (objects[i]->underMouse(x, y)) //shape got hit
        {
            std::cout << "selected object has id: " << objects[i]->getId() << std::endl;
            selectedIndex = i;
            currentAction = CurrentAction::Moving; //start moving
            repaint();
            return;
        }
    }
    deselect(); //nothing got hit -- deselect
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

void DrawingArea::updateFill(std::string fill)
{
    if (isValidSelection())
    {
        before = (objects[selectedIndex])->getXML();
        objects[selectedIndex]->setFill(fill);
        changesStack.addChange(before, (objects[selectedIndex])->getXML(), selectedIndex);
        repaint();
    }
}

std::string DrawingArea::getSelectedFill()
{
    if (isValidSelection())
    {
        return objects[selectedIndex]->getFill();
    }
    return "";
}

void DrawingArea::updateStroke(std::string stroke)
{
    if (isValidSelection())
    {
        before = (objects[selectedIndex])->getXML();
        objects[selectedIndex]->setStroke(stroke);
        changesStack.addChange(before, (objects[selectedIndex])->getXML(), selectedIndex);
        repaint();
    }
}

void DrawingArea::updateStrokeWidth(double strokeWidth)
{
    if (isValidSelection())
    {
        before = (objects[selectedIndex])->getXML();
        objects[selectedIndex]->setStrokeWidth(strokeWidth);
        changesStack.addChange(before, (objects[selectedIndex])->getXML(), selectedIndex);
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
            changesStack.addChange(before, (objects[selectedIndex])->getXML(), selectedIndex);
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
            changesStack.addChange(before, (objects[selectedIndex])->getXML(), selectedIndex);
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
            changesStack.addChange(before, (objects[selectedIndex])->getXML(), selectedIndex);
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
            changesStack.addChange(before, (objects[selectedIndex])->getXML(), selectedIndex);
            repaint();
        }
    }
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

void DrawingArea::createCircle()
{
   creatingShapeEnum = ShapeType::Circle;
}

void DrawingArea::createRect()
{
    creatingShapeEnum = ShapeType::Rect;
}

void DrawingArea::createRoundedRect()
{
    creatingShapeEnum = ShapeType::RoundedRect;
}

void DrawingArea::createLine()
{
    creatingShapeEnum = ShapeType::Line;
}

void DrawingArea::createText()
{
    creatingShapeEnum = ShapeType::Text;
}

void DrawingArea::createPolyline()
{
    creatingShapeEnum = ShapeType::Polyline;
}

void DrawingArea::createPolygon()
{
    creatingShapeEnum = ShapeType::Polygon;
}

void DrawingArea::copyObject()
{
    if (isValidSelection())
    {
        clipBoard->copyClip(objects[selectedIndex]->getXML());
    }
}

void DrawingArea::cutObject()
{
    if (isValidSelection())
    {
        std::string xml = objects[selectedIndex]->getXML();
        auto pos = xml.find(' ');
        std::string shape = xml.substr(1, pos - 1);
        clipBoard->cutClip(xml);
        objects.erase(objects.begin() + selectedIndex);
        changesStack.addChange(xml, "!" + shape + "!", selectedIndex);
        deselect();
        repaint();
    }
}

void DrawingArea::pasteObject()
{
    std::string xml = clipBoard->pasteClip();
    if (xml.empty())
        return;
    auto pos = xml.find(' ');
    std::string shape = xml.substr(1, pos - 1);
    undoRedoChanges({objects.size(), xml, "!" + shape + "!"});
    selectedIndex = objects.size() - 1;
    changesStack.addChange("!" + shape + "!", xml, selectedIndex);
    repaint();
}