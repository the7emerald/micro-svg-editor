#include <iostream>
#include <sstream>
#include <QColor>
#include <QPainter>
#include <QWidget>
#include <QApplication>
#include <QDebug>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QMainWindow>
#include <QGridLayout>
#include <QFileDialog>

#include "graphicsObject.h"
#include "boundingBox.h"
#include "drawingArea.h"
#include "parser.h"
#include "circle.h"
#include "rect.h"
#include "changeStack.h"

DrawingArea::DrawingArea()
{
    this->hide();
    changesStack.clearStacks();
    repaint();
}

void DrawingArea::newCanvas()
{
    objects.clear();
    selectedIndex = -1;
    size = NEW_SIZE;
    this->setFixedSize(size.first, size.second);
    this->show();
    changesStack.clearStacks();
    repaint();
}

void DrawingArea::deselect()
{
    selectedIndex = -1;
    isCreating = false;
    isMouseDown = false;
    isScaling = false;
    creatingShape = "";
    repaint();
}

void DrawingArea::updateFilePath(std::string file)
{
    objects.clear();
    selectedIndex = -1;
    if (file.empty())
    {
        this->hide();
        return;
    }
    objects = readSvgXml(file, size);            // get the circle objects
    this->setFixedSize(size.first, size.second); // give the drawing area some size
    this->show();
    changesStack.clearStacks();
    repaint();
}

void DrawingArea::paintEvent(QPaintEvent *)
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
        int x = event->pos().x();
        int y = event->pos().y();
        qDebug() << "Canvas clicked at:" << x << "," << y;
        if (creatingShape == "circle")
        {
            objects.push_back(std::make_unique<Circle>(x, y));
            selectedIndex = objects.size() - 1;
            isCreating = true;
            repaint();
        }
        else if (creatingShape == "rect")
        {
            objects.push_back(std::make_unique<Rect>(x, y));
            selectedIndex = objects.size() - 1;
            isCreating = true;
            repaint();
        }
        else
            selectWidget(x, y);
        isMouseDown = true;
        mouseStartCoord = {x, y};
        if (isValidSelection())
        {
            before = (objects[selectedIndex])->getXML();
        }
    }
}

void DrawingArea::mouseMoveEvent(QMouseEvent *event)
{
    if (isMouseDown)
    {
        int x = event->pos().x();
        int y = event->pos().y();
        if (isCreating)
        {
            objects[selectedIndex]->creatingObject(x, y);
            repaint();
        }
        else if (isValidSelection() && !isScaling)
        {
            objects[selectedIndex]->moveObject(-mouseStartCoord.first + x, -mouseStartCoord.second + y);
            mouseStartCoord = {x, y};
            repaint();
        }
        else if (isValidSelection() && isScaling)
        {
            objects[selectedIndex]->scaleObject(-mouseStartCoord.first + x, -mouseStartCoord.second + y);
            mouseStartCoord = {x, y};
            repaint();
        }
        qDebug() << "Mouse moved at:" << x << "," << y;
    }
}

void DrawingArea::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && isMouseDown)
    {
        isMouseDown = false;
        isScaling = false;
        isCreating = false;
        creatingShape = "";
        if (isValidSelection())
        {
            std::string after = (objects[selectedIndex])->getXML();
            std::cout << after << std::endl;
            if (after != before)
            {
                changesStack.addChange(before, after, &objects[selectedIndex]);
            }
            before = "";
        }
    }
}

void DrawingArea::undo()
{
    auto change = changesStack.undo();
    if (change.first == nullptr)
        return;
    deselect();
    std::cout << (*change.first)->getId() << std::endl;
    std::string toStrip = change.second;
    std::cout << toStrip << std::endl;
    auto pos = toStrip.find(' ');
    toStrip.erase(0, pos + 1);
    std::cout << toStrip << std::endl;
    (*change.first)->init(toStrip, (*change.first)->getLayer());
    repaint();
}

void DrawingArea::redo()
{
    auto change = changesStack.redo();
    if (change.first == nullptr)
        return;
    deselect();
    std::string toStrip = change.second;
    auto pos = toStrip.find(' ');
    toStrip.erase(0, pos + 1);
    (*change.first)->init(toStrip, (*change.first)->getLayer());
    repaint();
}

bool DrawingArea::isValidSelection()
{
    return (selectedIndex != -1 && selectedIndex < objects.size());
}

void DrawingArea::selectWidget(int x, int y)
{
    if (isValidSelection())
    {
        if (objects[selectedIndex]->boundingBoxUnderMouse(x, y))
        {
            isScaling = true;
            return;
        }
    }
    for (int i = objects.size() - 1; i >= 0; i--)
    {
        if (objects[i]->underMouse(x, y))
        {
            std::cout << "selected object has id: " << objects[i]->getId() << std::endl;
            selectedIndex = i;
            repaint();
            return;
        }
    }
    deselect();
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
        changesStack.addChange(before, (objects[selectedIndex])->getXML(), &objects[selectedIndex]);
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
        changesStack.addChange(before, (objects[selectedIndex])->getXML(), &objects[selectedIndex]);
        repaint();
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

void DrawingArea::createCircle()
{
    creatingShape = "circle";
}

void DrawingArea::createRect()
{
    creatingShape = "rect";
}