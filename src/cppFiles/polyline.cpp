#include "polyline.h"

#include <sstream>

#include <QPainterPath>

#include "boundingBox.h"
#include "parser.h"
#include "shapeEnums.h"

Polyline::Polyline(std::string xml, int layer)
{
    init(xml, layer, ShapeType::Polyline);
}

Polyline::Polyline(double x, double y, int layer, std::string fill, std::string stroke, double strokeWidth)
{
    this->x = x;
    this->y = y;
    this->layer = layer;
    this->fill = fill;
    this->stroke = stroke;
    this->strokeWidth = strokeWidth;
    this->shapeType = ShapeType::Polyline;
    this->points.clear();
    this->points.emplace_back(x, y);
    setId(generateRandomId());
}

void Polyline::updateShapeForRender() // update the local coords to global
{
    for (auto &i : points)
    {
        i.first = getGlobalX(i.first);
        i.second = getGlobalY(i.second);
    }
    parsedTransform->reset();
}

void Polyline::creatingObject(int x, int y) // track the mouse and record the points at intervals defined by createTolerance
{
    if (points.empty())
        points.emplace_back(x, y);
    else
    {
        double dx = (points.back().first - x);
        double dy = (points.back().second - y);
        if (dx * dx + dy * dy < CREATE_TOLERANCE * CREATE_TOLERANCE) // if mouse moved atleast this dostance than record a new point in the drawing
            return;
        points.emplace_back(x, y);
    }
}

bool Polyline::setPropValuePair(std::string propName, std::string propValue)
{
    // parse the points attribute into a vector of points
    if (propName != "points")
        return false;
    points.clear();
    int i = 0;
    int start = 0;
    int cnt = 0;
    char moveType = ' ';
    while (i < propValue.size())
    {
        while (i < propValue.size() && propValue[i] == ' ')
            i++;
        start = i;
        while (i < propValue.size() && propValue[i] != ' ' && propValue[i] != ',')
            i++;
        std::string attribute = propValue.substr(start, i - start);
        if (cnt == 0)
        {
            points.emplace_back();
            points.back().first = std::stod(attribute);
            cnt++;
        }
        else
        {
            points.back().second = std::stod(attribute);
            cnt = 0;
        }
        i++;
        start = i;
        continue;
    }
    return true;
}

std::string Polyline::getPersonalXML() const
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

void Polyline::drawShape(QPainter &painter) //draw the polyline
{
    QPolygon polyline;
    for (auto &i : points)
    {
        polyline << QPoint(i.first, i.second);
    }
    painter.drawPolyline(polyline);
}

void Polyline::updateBoundingBox() //set bbox using Qt functions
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
    boundingBox->update(std::pair<double, double>(pathBoundingBox.x(), pathBoundingBox.y()), std::pair<double, double>(pathBoundingBox.x() + pathBoundingBox.width(), pathBoundingBox.y() + pathBoundingBox.height()));
}

bool Polyline::underMouse(int x, int y) //check if mouse over the olyline
{
    getLocalMouse(x, y);
    return pathBoundingBox.contains(x, y);
}