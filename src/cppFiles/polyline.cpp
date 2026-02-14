#include "polyline.h"
#include "boundingBox.h"
#include "parser.h"
#include "shapeEnums.h"

#include <iostream>
#include <sstream>
#include <QDebug>

Polyline::Polyline(std::string xml, int layer)
{
    init(xml, layer,ShapeType::Polyline);
}

Polyline::Polyline(ld x, ld y, int layer, std::string fill, std::string stroke, ld strokeWidth)
{
    this->x = x;
    this->y = y;
    this->layer = layer;
    this->fill = fill;
    this->stroke = stroke;
    this->strokeWidth = strokeWidth;
    this->points.clear();
    this->points.emplace_back(x, y);
    setId(generateRandomId());
    print();
    setBoundingBox();
}

void Polyline::setShapeTransform()
{
    for(auto &i : points)
    {
        i.first = getGlobalX(i.first);
        i.second = getGlobalY(i.second);
    }

    parsedTransform.translate.x = 0;
    parsedTransform.translate.y = 0;
    parsedTransform.scale.x = 1;
    parsedTransform.scale.y = 1;
}

void Polyline::creatingObject(int x, int y)
{
    if (points.empty())
        points.emplace_back(x, y);
    else
    {
        ld dx = (points.back().first - x);
        ld dy = (points.back().second - y);
        if (dx * dx + dy * dy < createTolerance * createTolerance)
            return;
        points.emplace_back(x, y);
    }
    setBoundingBox();
}

bool Polyline::setPropValuePair(std::string propName, std::string propValue)
{
    if (propName != "points")
        return false;
    points.clear();
    int i = 0;
    int start = 0;
    int cnt = 0;
    char moveType = ' ';
    while (i < propValue.size())
    {
        while (i < propValue.size() && propValue[i] == ' ') // take care of "M 80" and "M   80"
            i++;
        start = i;
        while (i < propValue.size() && propValue[i] != ' ' && propValue[i] != ',')
            i++;
        std::string attribute = propValue.substr(start, i - start);
        std::cout << attribute << std::endl;
        if (cnt == 0)
        {
            points.emplace_back();
            points.back().first = std::stold(attribute);
            cnt++;
        }
        else
        {
            points.back().second = std::stold(attribute);
            cnt = 0;
        }
        i++;
        start = i;
        continue;
    }
    return true;
}

void Polyline::print() const
{
    GraphicsObject::print();
    std::cout << "I am a polyline" << std::endl;
}

std::string Polyline::getPersonalXML() const
{
    std::ostringstream buff;
    buff << "polyline points=\"";
    for (auto &i : points)
    {
        buff << i.first << "," << i.second << " ";
    }
    buff << "\"";
    return buff.str();
}

void Polyline::drawShape(QPainter &painter)
{
    // GraphicsObject::draw(painter);
    qDebug() << "Drawing polyline at";
    QPolygon polyline;
    for (auto &i : points)
    {
        polyline << QPoint(i.first, i.second);
    }
    painter.drawPolyline(polyline);
}

void Polyline::setBoundingBox()
{
    QPainterPath path;
    QPolygon polyline;
    for (auto &i : points)
    {
        polyline << QPoint(i.first, i.second);
    }
    path.addPolygon(polyline);
    pathBoundingBox = path.boundingRect();
    double pad = strokeWidth / 2.0;
    pathBoundingBox.adjust(-pad, -pad, pad, pad);
    boundingBox = new BoundingBox(std::pair<ld, ld>(pathBoundingBox.x(), pathBoundingBox.y()), std::pair<ld, ld>(pathBoundingBox.x() + pathBoundingBox.width(), pathBoundingBox.y() + pathBoundingBox.height()));
}

bool Polyline::underMouse(int x, int y)
{
    getLocalMouse(x, y);
    return pathBoundingBox.contains(x, y);
}