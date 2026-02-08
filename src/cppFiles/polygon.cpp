#include "polygon.h"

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
