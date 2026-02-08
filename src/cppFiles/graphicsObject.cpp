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

void GraphicsObject::init(std::string xml, int layer)
{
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
        setTransform(propValue);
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
    }
    else
        pen = Qt::NoPen;
    painter.setPen(pen);
    painter.save();
    painter.translate(transformX, transformY);
    drawShape(painter);
    painter.restore();
}

void GraphicsObject::print()
{
    std::cout << "Element ID: " << id << ", X: " << x << ", Y: " << y << ", Fill: " << fill << ", Stroke: " << stroke << ", Stroke Width: " << strokeWidth << std::endl;
}

void GraphicsObject::paintBoundingBox(QPainter &painter)
{
    painter.setBrush(Qt::NoBrush);
    QPen pen;

    pen.setColor(toQColor("grey"));
    pen.setWidthF(1);
    painter.setPen(pen);
    painter.setPen(pen);
    painter.save();
    painter.translate(transformX, transformY);
    drawBoundingBox(painter);
    painter.restore();
}

void GraphicsObject::drawShape(QPainter &painter) {}
void GraphicsObject::drawBoundingBox(QPainter &painter) {}

void GraphicsObject::moveObject(int x, int y) {}

void GraphicsObject::getLocalMouse(int &x, int &y)
{
    QTransform transform;
    transform.translate(transformX, transformY);
    QPointF point = transform.inverted().map(QPointF(x, y));
    x = point.x();
    y = point.y();
}

bool GraphicsObject::underMouse(int x, int y) { return false; }

void GraphicsObject::setId(std::string id) { this->id = id; }
void GraphicsObject::setX(ld x) { this->x = x; }
void GraphicsObject::setY(ld y) { this->y = y; }
void GraphicsObject::setTransformX(ld x) { transformX = x; }
void GraphicsObject::setTransformY(ld y) { transformY = y; }

void GraphicsObject::setTransform(std::string propValue)
{
    int i = 0;
    int start = 0;
    int cnt = 0;
    // std::cout<<"transofmring"<<std::endl;
    bool translateProp = false;
    while (i < propValue.size())
    {
        while (i < propValue.size() && (propValue[i] == ' ' || propValue[i] == '(' || propValue[i] == ',' || propValue[i] == ')'))
            i++;
        start = i;
        while (i < propValue.size() && propValue[i] != ' ' && propValue[i] != '(' && propValue[i] != ',' && propValue[i] != ')')
            i++;
        std::string attribute = propValue.substr(start, i - start);
        std::cout << attribute << std::endl;
        if (attribute == "translate")
        {
            translateProp = true;
        }
        else if (isNumber(attribute))
        {
            if (translateProp)
            {
                if (cnt == 0)
                    transformX = std::stold(attribute);
                if (cnt == 1)
                    transformY = std::stold(attribute);
                cnt++;
                if (cnt == 2)
                {
                    return;
                }
            }
            else
            {
                transformY = 0;
                return;
            }
        }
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
void GraphicsObject::setStrokeWidth(ld strokeWidth) { this->strokeWidth = strokeWidth; }
void GraphicsObject::setLayer(int layer) { this->layer = layer; }

std::string GraphicsObject::getId() { return id; }
ld GraphicsObject::getX() { return x; }
ld GraphicsObject::getY() { return y; }
std::string GraphicsObject::getFill() { return fill; }
std::string GraphicsObject::getStroke() { return stroke; }
ld GraphicsObject::getStrokeWidth() { return strokeWidth; }
