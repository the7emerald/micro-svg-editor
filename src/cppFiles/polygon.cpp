#include "polygon.h"

#include <cmath>
#include <sstream>

#include "boundingBox.h"
#include "helperFunctions.h"
#include "shapeEnums.h"

Polygon::Polygon(std::string xml, int layer)
{
    init(xml, layer, ShapeType::Polygon);
}

Polygon::Polygon(double x, double y, int layer, std::string fill, std::string stroke, double strokeWidth)
{
    this->layer = layer;
    this->fill = fill;
    this->stroke = stroke;
    this->strokeWidth = strokeWidth;
    this->shapeType = ShapeType::Polygon;
    this->points.clear();
    this->mouseStartCreatingCoords = {x, y};
    setId(generateRandomId());
}

void Polygon::updateShapeForRender() // convert local acoords to global and reset the transform
{
    for (auto &i : points)
    {
        i.first = getGlobalX(i.first);
        i.second = getGlobalY(i.second);
    }
    minX = getGlobalX(minX);
    maxX = getGlobalX(maxX);
    minY = getGlobalY(minY);
    maxY = getGlobalY(maxY);
    parsedTransform->reset();
}

void Polygon::creatingObject(int x, int y) // create a regular hexagon
{
    int dx = x - mouseStartCreatingCoords.first;
    int dy = y - mouseStartCreatingCoords.second;
    double maxDist = std::max(abs(dx), abs(dy)); // maintain aspect ratio for regular hexagon
    points.clear();                          // reset the points vector
    double rt3 = maxDist / sqrt(3);
    // add 6 points
    points.emplace_back(mouseStartCreatingCoords.first + maxDist / 2, mouseStartCreatingCoords.second);
    points.emplace_back(mouseStartCreatingCoords.first + maxDist, mouseStartCreatingCoords.second + (maxDist - rt3) / 2);
    points.emplace_back(mouseStartCreatingCoords.first + maxDist, mouseStartCreatingCoords.second + (maxDist + rt3) / 2);
    points.emplace_back(mouseStartCreatingCoords.first + maxDist / 2, mouseStartCreatingCoords.second + maxDist);
    points.emplace_back(mouseStartCreatingCoords.first, mouseStartCreatingCoords.second + (maxDist + rt3) / 2);
    points.emplace_back(mouseStartCreatingCoords.first, mouseStartCreatingCoords.second + (maxDist - rt3) / 2);
    minX = mouseStartCreatingCoords.first;
    maxX = mouseStartCreatingCoords.first + maxDist;
    minY = mouseStartCreatingCoords.second;
    maxY = mouseStartCreatingCoords.second + maxDist;
}

bool Polygon::setPropValuePair(std::string propName, std::string propValue)
{
    // parse the points attribute into the points vector
    if (propName != "points")
        return false;
    points.clear();
    int i = 0;
    int start = 0;
    int cnt = 0;
    char moveType = ' ';
    while (i < propValue.size())
    {
        while (i < propValue.size() && propValue[i] == ' ') // ignore spaces
            i++;
        start = i;
        while (i < propValue.size() && propValue[i] != ' ' && propValue[i] != ',')
            i++;
        std::string attribute = propValue.substr(start, i - start);
        if (cnt == 0)
        {
            points.emplace_back();
            points.back().first = std::stod(attribute);
            minX = std::min(minX, points.back().first);
            maxX = std::max(maxX, points.back().first);
            cnt++;
        }
        else
        {
            points.back().second = std::stod(attribute);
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

std::string Polygon::getPersonalXML() const
{
    std::ostringstream buff;
    buff << getShapeTag(shapeType) << " points=\"";
    for (auto &i : points)
    {
        buff << i.first << "," << i.second << " ";
    }
    buff << "\"";
    return buff.str();
}

void Polygon::drawShape(QPainter &painter) //render the shape
{
    QPolygon polygon;
    for (auto &i : points)
    {
        polygon << QPoint(i.first, i.second);
    }
    painter.drawPolygon(polygon);
}

void Polygon::updateBoundingBox()
{
    boundingBox->update(std::pair<double, double>(minX, minY), std::pair<double, double>(maxX, maxY));
}

bool Polygon::underMouse(int x, int y) //use raycast algo to detect mouse inside the polygon
{
    getLocalMouse(x, y);
    if (x < minX || x > maxX || y < minY || y > maxY)
        return false;
    bool inside = false;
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