#include "path.h"
#include "parser.h"
#include "boundingBox.h"
#include "shapeEnums.h"

#include <iostream>
#include <sstream>
#include <QDebug>
#include <QPainterPath>

PathMove::PathMove(char type)
{
    this->type = type;
}
void PathMove::print()
{
    std::cout << type << " ";
    for (auto i : coords)
        std::cout << i << " ";
    std::cout << std::endl;
}

Path::Path(std::string xml, int layer)
{
    init(xml, layer, ShapeType::Path);
}

bool Path::setPropValuePair(std::string propName, std::string propValue)
{
    if (propName != "d")
        return false;
    moves.clear();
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
        if (attribute == "Q")
        {
            moveType = 'Q';
            moves.push_back(std::make_unique<PathMove>('Q'));
        }
        else if (attribute == "M")
        {
            moveType = 'M';
            moves.push_back(std::make_unique<PathMove>('M'));
        }
        else if (attribute == "L")
        {
            moveType = 'L';
            moves.push_back(std::make_unique<PathMove>('L'));
        }
        else if (attribute == "Z")
        {
            moves.push_back(std::make_unique<PathMove>('Z'));
        }
        else if (isNumber(attribute))
        {
            if (moveType == ' ')
            {
                moveType = 'L';
                moves.push_back(std::make_unique<PathMove>('L'));
            }
            moves.back()->coords.push_back(std::stold(attribute));
            cnt++;
            if (cnt == numAtt.at(moveType))
            {
                moves.back()->print();
                moveType = ' ';
                cnt = 0;
            }
        }
        i++;
        start = i;
        continue;
    }
    return true;
}

void Path::print() const
{
    GraphicsObject::print();
    std::cout << "I am a path" << std::endl;
}

std::string Path::getPersonalXML() const
{
    std::ostringstream buff;
    buff << "path d=\"";
    for (auto &i : moves)
    {
        if (i->type == 'M')
            buff << "M " << i->coords[0] << " " << i->coords[1] << " ";
        else if (i->type == 'L')
            buff << "L " << i->coords[0] << " " << i->coords[1] << " ";
        else if (i->type == 'Q')
            buff << "Q " << i->coords[0] << " " << i->coords[1] << " " << i->coords[2] << " " << i->coords[3] << " ";
        else if (i->type == 'Z')
            buff << "Z ";
    }
    buff << "\"";
    return buff.str();
}

void Path::drawShape(QPainter &painter)
{
    qDebug() << "Drawing path at";
    QPainterPath path;
    for (auto &i : moves)
    {
        i->print();
        if (i->type == 'M')
            path.moveTo(i->coords[0], i->coords[1]);
        else if (i->type == 'L')
            path.lineTo(i->coords[0], i->coords[1]);
        else if (i->type == 'Q')
            path.quadTo(i->coords[0], i->coords[1], i->coords[2], i->coords[3]);
        else if (i->type == 'Z')
            path.closeSubpath();
    }
    painter.drawPath(path);
    pathBoundingBox = path.boundingRect();
    double pad = strokeWidth / 2.0;
    pathBoundingBox.adjust(-pad, -pad, pad, pad);
}

void Path::setBoundingBox()
{
    QPainterPath path;
    for (auto &i : moves)
    {
        i->print();
        if (i->type == 'M')
            path.moveTo(i->coords[0], i->coords[1]);
        else if (i->type == 'L')
            path.lineTo(i->coords[0], i->coords[1]);
        else if (i->type == 'Q')
            path.quadTo(i->coords[0], i->coords[1], i->coords[2], i->coords[3]);
        else if (i->type == 'Z')
            path.closeSubpath();
    }
    pathBoundingBox = path.boundingRect();
    double pad = strokeWidth / 2.0;
    pathBoundingBox.adjust(-pad, -pad, pad, pad);
    boundingBox->update(std::pair<ld, ld>(pathBoundingBox.x(), pathBoundingBox.y()), std::pair<ld, ld>(pathBoundingBox.x() + pathBoundingBox.width(), pathBoundingBox.y() + pathBoundingBox.height()));
}

bool Path::underMouse(int x, int y)
{
    getLocalMouse(x, y);
    return pathBoundingBox.contains(x, y);
}
