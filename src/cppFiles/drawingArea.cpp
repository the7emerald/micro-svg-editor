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
#include "clipboard.h"
#include "boundingBox.h"
#include "drawingArea.h"
#include "parser.h"
#include "circle.h"
#include "rect.h"
#include "line.h"
#include "text.h"
#include "polyline.h"
#include "polygon.h"
#include "changeStack.h"
#include "mainWindow.h"

DrawingArea::DrawingArea(MainWindow *mw)
{
    mainWindow = mw;
    clipBoard = new ClipBoard();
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
    mainWindow->toggleShapeEditTools(false);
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
    objects = parseSVG(file, size);            // get the circle objects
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
            mainWindow->toggleShapeEditTools(true);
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
            mainWindow->toggleShapeEditTools(true);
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
            objects[selectedIndex]->scaleObject(x, y);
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
            changesStack.addChange(before, after, selectedIndex);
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
            changesStack.addChange(before, after, selectedIndex);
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
    else if (creatingShape == "rrect")
    {
        objects.push_back(std::make_unique<Rect>(x, y, objects.size(), 0, 0, 50, 50));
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
    else if (creatingShape == "polyline")
    {
        objects.push_back(std::make_unique<Polyline>(x, y, objects.size()));
        selectedIndex = objects.size() - 1;
        isCreating = true;
        repaint();
    }
    else if (creatingShape == "polygon")
    {
        objects.push_back(std::make_unique<Polygon>(x, y, objects.size()));
        selectedIndex = objects.size() - 1;
        isCreating = true;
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
    if (isValidSelection())
    {
        if (objects[selectedIndex]->boundingBoxUnderMouse(x, y))
        {
            isScaling = true;
            objects[selectedIndex]->startScaling(x, y);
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
        if (Text *myText = dynamic_cast<Text *>(objects[selectedIndex].get()))
        {
            before = (objects[selectedIndex])->getXML();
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
        if (Text *myText = dynamic_cast<Text *>(objects[selectedIndex].get()))
        {
            before = (objects[selectedIndex])->getXML();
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
        if (Rect *myRect = dynamic_cast<Rect *>(objects[selectedIndex].get()))
        {
            before = (objects[selectedIndex])->getXML();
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
        if (Rect *myRect = dynamic_cast<Rect *>(objects[selectedIndex].get()))
        {
            before = (objects[selectedIndex])->getXML();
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
    creatingShape = "circle";
}

void DrawingArea::createRect()
{
    creatingShape = "rect";
}

void DrawingArea::createRoundedRect()
{
    creatingShape = "rrect";
}

void DrawingArea::createLine()
{
    creatingShape = "line";
}

void DrawingArea::createText()
{
    creatingShape = "text";
}

void DrawingArea::createPolyline()
{
    creatingShape = "polyline";
}

void DrawingArea::createPolygon()
{
    creatingShape = "polygon";
}

void DrawingArea::copyObject()
{
    if (isValidSelection())
    {
        clipBoard->copyClip(objects[selectedIndex]->getXML());
        std::cout << "hehe" << std::endl;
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