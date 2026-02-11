#include "polygon.h"
#include "boundingBox.h"

#include <iostream>
#include <sstream>
#include <QDebug>

Polygon::Polygon(std::string xml, int layer)
{
    init(xml, layer);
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

void Polygon::print()
{
    GraphicsObject::print();
    std::cout << "I am a polygon" << std::endl;
}

std::string Polygon::getPersonalXML()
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

void Polygon::setBoundingBox(){
    boundingBox=new BoundingBox(std::pair<ld, ld>(minX, minY), std::pair<ld, ld>(maxX, maxY));
}

bool Polygon::underMouse(int x, int y){
    getLocalMouse(x, y);
    if(x<minX || x>maxX || y<minY || y>maxY)
        return false;
    bool inside = false;
    // use raycast algo
    int j=points.size()-1;
    for (int i = 0; i < points.size(); i++)
    {
        if ((points[i].second > y) != (points[j].second > y)){
            if (x < (points[j].first - points[i].first) * (y - points[i].second) / (points[j].second - points[i].second) + points[i].first)
            inside = !inside;
        }
        j = i;
    }
    return inside;
}