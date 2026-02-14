#include "polygon.h"
#include "boundingBox.h"
#include "parser.h"
#include "shapeEnums.h"

#include <iostream>
#include <cmath>
#include <sstream>
#include <QDebug>

Polygon::Polygon(std::string xml, int layer)
{
    init(xml, layer,ShapeType::Polygon);
}

Polygon::Polygon(ld x, ld y, int layer, std::string fill, std::string stroke, ld strokeWidth)
{
    this->layer = layer;
    this->fill = fill;
    this->stroke = stroke;
    this->strokeWidth = strokeWidth;
    this->points.clear();
    this->initalCoords = {x, y};
    setId(generateRandomId());
    print();
    setBoundingBox();
}

void Polygon::setShapeTransform()
{
    for(auto &i : points)
    {
        i.first = getGlobalX(i.first);
        i.second = getGlobalY(i.second);
    }

    minX = getGlobalX(minX);
    maxX = getGlobalX(maxX);
    minY = getGlobalY(minY);
    maxY = getGlobalY(maxY);

    parsedTransform.translate.x = 0;
    parsedTransform.translate.y = 0;
    parsedTransform.scale.x = 1;
    parsedTransform.scale.y = 1;
}

void Polygon::creatingObject(int x, int y)
{
    int dx = x - initalCoords.first;
    int dy = y - initalCoords.second;
    ld maxDist = std::max(abs(dx), abs(dy));
    points.clear();
    ld rt3 = maxDist / sqrt(3);
    points.emplace_back(initalCoords.first + maxDist / 2, initalCoords.second);
    points.emplace_back(initalCoords.first + maxDist, initalCoords.second + (maxDist - rt3) / 2);
    points.emplace_back(initalCoords.first + maxDist, initalCoords.second + (maxDist + rt3) / 2);
    points.emplace_back(initalCoords.first + maxDist / 2, initalCoords.second + maxDist);
    points.emplace_back(initalCoords.first, initalCoords.second + (maxDist + rt3) / 2);
    points.emplace_back(initalCoords.first, initalCoords.second + (maxDist - rt3) / 2);
    minX = initalCoords.first;
    maxX = initalCoords.first + maxDist;
    minY = initalCoords.second;
    maxY = initalCoords.second + maxDist;
    setBoundingBox();
}

bool Polygon::setPropValuePair(std::string propName, std::string propValue)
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
            minX = std::min(minX, points.back().first);
            maxX = std::max(maxX, points.back().first);
            cnt++;
        }
        else
        {
            points.back().second = std::stold(attribute);
            minY = std::min(minY, points.back().second);
            maxY = std::max(maxY, points.back().second);
            cnt = 0;
        }
        i++;
        start = i;
        continue;
    }
    return true;
}

void Polygon::print() const
{
    GraphicsObject::print();
    std::cout << "I am a polygon" << std::endl;
}

std::string Polygon::getPersonalXML() const
{
    std::ostringstream buff;
    buff << "polygon points=\"";
    for (auto &i : points)
    {
        buff << i.first << "," << i.second << " ";
    }
    buff << "\"";
    return buff.str();
}

void Polygon::drawShape(QPainter &painter)
{
    // GraphicsObject::draw(painter);
    qDebug() << "Drawing polygon at";
    QPolygon polygon;
    for (auto &i : points)
    {
        polygon << QPoint(i.first, i.second);
    }
    painter.drawPolygon(polygon);
}

void Polygon::setBoundingBox()
{
    boundingBox = new BoundingBox(std::pair<ld, ld>(minX, minY), std::pair<ld, ld>(maxX, maxY));
}

bool Polygon::underMouse(int x, int y)
{
    getLocalMouse(x, y);
    if (x < minX || x > maxX || y < minY || y > maxY)
        return false;
    bool inside = false;
    // use raycast algo
    int j = points.size() - 1;
    for (int i = 0; i < points.size(); i++)
    {
        if ((points[i].second > y) != (points[j].second > y))
        {
            if (x < (points[j].first - points[i].first) * (y - points[i].second) / (points[j].second - points[i].second) + points[i].first)
                inside = !inside;
        }
        j = i;
    }
    return inside;
}