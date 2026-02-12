#include <parser.h>
#include <QPainter>
#include <QColor>
#include <QPen>
#include <QDebug>
#include <fstream>
#include <string>
#include <vector>
#include <iostream>
#include <algorithm>
#include <sstream>

#include "graphicsObject.h"
#include "boundingBox.h"
#include "heheTransform.h"

GraphicsObject::~GraphicsObject()
{
    if (boundingBox != nullptr)
    {
        delete boundingBox;
    }
}

void GraphicsObject::init(std::string xml, int layer)
{
    parsedTransform.translate.x = 0;
    parsedTransform.translate.y = 0;
    parsedTransform.scale.x = 1;
    parsedTransform.scale.y = 1;

    this->layer = layer;
    removeEndline(xml);
    int i = 0;
    int start = 0;
    while (i < xml.size())
    {
        while (i < xml.size() && xml[i] == ' ')
            i++;
        start = i;
        while (i < xml.size() && xml[i] != '=' && xml[i] != ' ')
            i++;
        if (i == xml.size()) // no spaces for propValue:error
            break;
        std::string propName, propValue;
        propName = xml.substr(start, i - start);

        while (i < xml.size() && xml[i] == ' ')
            i++;
        i += 2;
        start = i;
        while (i < xml.size() && xml[i] != '"' && xml[i] != '\'')
            i++;
        propValue = xml.substr(start, i - start);
        i++;
        start = i;
        std::cout << "Prop name is " << propName << " and prop value is " << propValue << std::endl;
        if (GraphicsObject::setPropValuePair(propName, propValue))
            continue;
        setPropValuePair(propName, propValue);
    }
    if (id == "Default")
        setId(generateRandomId());
    print();
    setBoundingBox();
}

void GraphicsObject::undoRedo(std::string xml)
{
    init(xml, layer);
}

bool GraphicsObject::setPropValuePair(std::string propName, std::string propValue)
{
    if (propName == "id")
        setId(propValue);
    else if (propName == "style")
        setStyle(propValue);
    else if (propName == "fill")
        setFill(propValue);
    else if (propName == "stroke")
        setStroke(propValue);
    else if (propName == "stroke-width")
        setStrokeWidth(std::stold(propValue));
    else if (propName == "transform")
        setHeheTransform(propValue);
    else
        return false;
    return true;
}

void GraphicsObject::draw(QPainter &painter)
{
    if (fill != "none")
        painter.setBrush(toQColor(fill));
    else
        painter.setBrush(Qt::NoBrush);

    QPen pen;
    pen.setJoinStyle(Qt::MiterJoin);
    if (stroke != "none")
    {
        pen.setColor(toQColor(stroke));
        pen.setWidthF(strokeWidth);
        pen.setCosmetic(true);
    }
    else
        pen = Qt::NoPen;
    painter.setPen(pen);
    painter.save();
    setTransform();
    painter.setTransform(transform);
    drawShape(painter);
    painter.restore();
}

void GraphicsObject::print()
{
    std::cout << "Element ID: " << id << ", X: " << x << ", Y: " << y << ", Fill: " << fill << ", Stroke: " << stroke << ", Stroke Width: " << strokeWidth << std::endl;
    std::cout << "Parsed Transform: Translate(" << parsedTransform.translate.x << "," << parsedTransform.translate.y << ") Scale(" << parsedTransform.scale.x << "," << parsedTransform.scale.y << ")" << std::endl;
}

void GraphicsObject::paintBoundingBox(QPainter &painter)
{
    boundingBox->draw(painter, parsedTransform.scale.x, parsedTransform.scale.y, parsedTransform.translate.x, parsedTransform.translate.y);
}

std::string GraphicsObject::getStyleXML()
{
    std::ostringstream styleBuff;
    styleBuff << "fill=\"" << fill << "\" ";
    styleBuff << "stroke=\"" << stroke << "\" ";
    styleBuff << "stroke-width=\"" << strokeWidth << "\" ";
    styleBuff << "vector-effect=\"non-scaling-stroke\" ";
    return styleBuff.str();
}

std::string GraphicsObject::getTransformXML()
{
    std::ostringstream transBuff;
    transBuff << "transform=\"translate(" << parsedTransform.translate.x << "," << parsedTransform.translate.y << ")";
    transBuff << " scale(" << parsedTransform.scale.x << "," << parsedTransform.scale.y << ")\" ";
    return transBuff.str();
}

std::string GraphicsObject::getXML()
{
    std::ostringstream xmlBuff;
    xmlBuff << "<";
    xmlBuff << getPersonalXML() << " ";
    xmlBuff << "id=\"" << id << "\" ";
    xmlBuff << getStyleXML() << " ";
    xmlBuff << getTransformXML() << " ";
    xmlBuff << "/>";
    return xmlBuff.str();
}

std::string GraphicsObject::getPersonalXML() { return ""; }

void GraphicsObject::drawShape(QPainter &painter) {}
void GraphicsObject::setBoundingBox() {}

void GraphicsObject::creatingObject(int x, int y) {}

bool GraphicsObject::boundingBoxUnderMouse(int x, int y)
{
    getLocalMouse(x, y);
    return boundingBox->underMouse(x, y, anchorX, anchorY, scaleAnchorX, scaleAnchorY);
}

void GraphicsObject::moveObject(int x, int y)
{
    parsedTransform.moveTranslate(x, y);
}

void GraphicsObject::startScaling(int x, int y)
{
    scalingMouseCoord = std::make_pair(x, y);
}

void GraphicsObject::scaleObject(int x, int y)
{
    ld dx = x - scalingMouseCoord.first;
    ld dy = y - scalingMouseCoord.second;
    startScaling(x, y);
    x = dx;
    y = dy;
    x *= scaleAnchorX;
    y *= scaleAnchorY;
    ld currW = parsedTransform.scale.x * (boundingBox->getX2() - boundingBox->getX1());
    ld currH = parsedTransform.scale.y * (boundingBox->getY2() - boundingBox->getY1());
    ld newWidth = currW + x;
    ld newHeight = currH + y;
    if (newWidth <= 0 || newHeight <= 0)
        return;
    ld scaleX = newWidth / currW;
    ld scaleY = newHeight / currH;

    parsedTransform.translate.x += anchorX * (1 - scaleX) * parsedTransform.scale.x;
    parsedTransform.translate.y += anchorY * (1 - scaleY) * parsedTransform.scale.y;

    parsedTransform.moveScale(scaleX, scaleY);
}

void GraphicsObject::getLocalMouse(int &x, int &y)
{
    x = (x - parsedTransform.translate.x) / parsedTransform.scale.x;
    y = (y - parsedTransform.translate.y) / parsedTransform.scale.y;
}

bool GraphicsObject::underMouse(int x, int y) { return false; }

void GraphicsObject::setId(std::string id) { this->id = id; }
void GraphicsObject::setX(ld x) { this->x = x; }
void GraphicsObject::setY(ld y) { this->y = y; }

ld GraphicsObject::getGlobalX(ld x) { return x * parsedTransform.scale.x + parsedTransform.translate.x; }
ld GraphicsObject::getGlobalY(ld y) { return y * parsedTransform.scale.y + parsedTransform.translate.y; }
ld GraphicsObject::getGlobalLenX(ld x) { return x * parsedTransform.scale.x; }
ld GraphicsObject::getGlobalLenY(ld y) { return y * parsedTransform.scale.y; }

void GraphicsObject::setTransform()
{
    transform = QTransform();
    setShapeTransform();
    setBoundingBox();
}

void GraphicsObject::setShapeTransform()
{
    transform.translate(parsedTransform.translate.x, parsedTransform.translate.y);
    transform.scale(parsedTransform.scale.x, parsedTransform.scale.y);
}

void GraphicsObject::setHeheTransform(std::string propValue)
{
    int i = 0;
    int start = 0;
    int cnt = 0;
    std::string prop = "";
    while (i < propValue.size())
    {
        while (i < propValue.size() && (propValue[i] == ' ' || propValue[i] == '(' || propValue[i] == ',' || propValue[i] == ')'))
            i++;
        start = i;
        while (i < propValue.size() && propValue[i] != ' ' && propValue[i] != '(' && propValue[i] != ',' && propValue[i] != ')')
            i++;
        std::string attribute = propValue.substr(start, i - start);
        std::cout << attribute << std::endl;
        if (attribute == "translate" || attribute == "scale")
        {
            prop = attribute;
        }
        else if (isNumber(attribute))
        {
            if (prop == "translate")
            {
                if (cnt == 0)
                    parsedTransform.moveTranslate(std::stold(attribute), 0);
                if (cnt == 1)
                    parsedTransform.moveTranslate(0, std::stold(attribute));
                cnt++;
                if (cnt == 2)
                    cnt = 0;
            }
            else if (prop == "scale")
            {
                if (cnt == 0)
                    parsedTransform.moveScale(std::stold(attribute), 1);
                if (cnt == 1)
                    parsedTransform.moveScale(1, std::stold(attribute));
                cnt++;
                if (cnt == 2)
                    cnt = 0;
            }
        }
        else
            prop = "";
        i++;
        start = i;
        continue;
    }
}

void GraphicsObject::setStyle(std::string style)
{
    removeEndline(style);
    removeSpaces(style);
    std::string property;
    std::stringstream styleBuff(style);
    while (std::getline(styleBuff, property, ';'))
    {
        std::string propName, propValue;
        std::stringstream propBuff(property);
        std::getline(propBuff, propName, ':');
        std::getline(propBuff, propValue, ':');
        if (propName == "fill")
            setFill(propValue);
        if (propName == "stroke-width")
            setStrokeWidth(std::stold(propValue));
        if (propName == "stroke")
            setStroke(propValue);
    }
}
void GraphicsObject::setFill(std::string fill) { this->fill = fill; }
void GraphicsObject::setStroke(std::string stroke) { this->stroke = stroke; }
void GraphicsObject::setStrokeWidth(ld strokeWidth)
{
    this->strokeWidth = strokeWidth;
    setBoundingBox();
}
void GraphicsObject::setLayer(int layer) { this->layer = layer; }

std::string GraphicsObject::getId() { return id; }
ld GraphicsObject::getX() { return x; }
ld GraphicsObject::getY() { return y; }
std::string GraphicsObject::getFill() { return fill; }
std::string GraphicsObject::getStroke() { return stroke; }
ld GraphicsObject::getStrokeWidth() { return strokeWidth; }
int GraphicsObject::getLayer() { return layer; }
