#include <iostream>
#include <sstream>
#include <algorithm>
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
#include "line.h"
#include "text.h"
#include "changeStack.h"
#include "mainWindow.h"

DrawingArea::DrawingArea(MainWindow *mw)
{
    mainWindow = mw;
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
    mainWindow->hideShapeEditTools();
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
        if (creatingShape == "text")
        {
            objects.push_back(std::make_unique<Text>(x, y, objects.size()));
            selectedIndex = objects.size() - 1;
            repaint();
            before = "!text!";
            mainWindow->showShapeEditTools();
            return;
        }
        if (creatingShape != "")
            createShape(x, y);
        else
            selectWidget(x, y);
        isMouseDown = true;
        mouseStartCoord = {x, y};
        if (isValidSelection())
        {
            if (!isCreating)
                before = (objects[selectedIndex])->getXML();
            else
                before = "!" + creatingShape + "!";
            mainWindow->showShapeEditTools();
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
            std::cout << "adding change with :" << before << " and " << after << std::endl;
            changesStack.addChange(before, after, &objects[selectedIndex]);
            before = "";
        }
    }
    else if (event->button() == Qt::LeftButton && before == "!text!")
    {
        isMouseDown = false;
        isScaling = false;
        isCreating = false;
        creatingShape = "";
        if (isValidSelection())
        {
            std::string after = (objects[selectedIndex])->getXML();
            std::cout << after << std::endl;
            std::cout << "adding change with :" << before << " and " << after << std::endl;
            changesStack.addChange(before, after, &objects[selectedIndex]);
            before = "";
        }
    }
}

void DrawingArea::createShape(int x, int y)
{
    if (creatingShape == "circle")
    {
        objects.push_back(std::make_unique<Circle>(x, y, objects.size()));
        selectedIndex = objects.size() - 1;
        isCreating = true;
        repaint();
    }
    else if (creatingShape == "rect")
    {
        objects.push_back(std::make_unique<Rect>(x, y, objects.size()));
        selectedIndex = objects.size() - 1;
        isCreating = true;
        repaint();
    }
    else if (creatingShape == "line")
    {
        objects.push_back(std::make_unique<Line>(x, y, objects.size()));
        selectedIndex = objects.size() - 1;
        isCreating = true;
        repaint();
    }
}

void DrawingArea::undo()
{
    std::cout << "Current length of objects vector: " << objects.size() << std::endl;
    auto change = changesStack.undo();
    if (std::get<0>(change) == nullptr)
        return;
    deselect();
    std::cout << (*std::get<0>(change))->getId() << std::endl;
    if (std::get<1>(change)[0] == '!')
    {
        objects.erase(std::find(objects.begin(), objects.end(), *std::get<0>(change)));
        repaint();
        std::cout << "Current length of objects vector: " << objects.size() << std::endl;
        return;
    }

    std::string toStrip = std::get<1>(change);
    std::cout << toStrip << std::endl;
    auto pos = toStrip.find(' ');
    // std::string shape = toStrip.substr(0, pos);
    toStrip.erase(0, pos + 1);
    std::cout << toStrip << std::endl;
    // if (shape == "text")
    // {
    //     std::stringstream buff(toStrip);
    //     std::string tag, textData;
    //     std::getline(buff, tag, '>');
    //     std::getline(buff, textData, '<');
    //     (tag, textData,(*std::get<0>(change)));
    // }
    (*std::get<0>(change))->init(toStrip, (*std::get<0>(change))->getLayer());
    repaint();
}

void DrawingArea::redo()
{
    std::cout << "Current length of objects vector: " << objects.size() << std::endl;
    auto change = changesStack.redo();
    if (std::get<0>(change) == nullptr)
        return;
    deselect();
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
        else if (shape == "line")
        {
            objects.push_back(std::make_unique<Line>(toStrip, objects.size()));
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
    (*std::get<0>(change))->init(toStrip, (*std::get<0>(change))->getLayer());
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

void DrawingArea::updateStrokeWidth(double strokeWidth)
{
    if (isValidSelection())
    {
        before = (objects[selectedIndex])->getXML();
        objects[selectedIndex]->setStrokeWidth(strokeWidth);
        changesStack.addChange(before, (objects[selectedIndex])->getXML(), &objects[selectedIndex]);
        repaint();
    }
}

void DrawingArea::updateFontSize(double fontSize)
{
    if (isValidSelection())
    {
        if (Text *myText = dynamic_cast<Text *>(objects[selectedIndex].get()))
        {
            before = (objects[selectedIndex])->getXML();
            myText->setFontSize(fontSize);
            changesStack.addChange(before, (objects[selectedIndex])->getXML(), &objects[selectedIndex]);
            repaint();
        }
    }
}

void DrawingArea::updateText(std::string text)
{
    if (isValidSelection())
    {
        if (Text *myText = dynamic_cast<Text *>(objects[selectedIndex].get()))
        {
            before = (objects[selectedIndex])->getXML();
            myText->setText(text);
            changesStack.addChange(before, (objects[selectedIndex])->getXML(), &objects[selectedIndex]);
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

void DrawingArea::createCircle()
{
    creatingShape = "circle";
}

void DrawingArea::createRect()
{
    creatingShape = "rect";
}

void DrawingArea::createLine()
{
    creatingShape = "line";
}

void DrawingArea::createText()
{
    creatingShape = "text";
}