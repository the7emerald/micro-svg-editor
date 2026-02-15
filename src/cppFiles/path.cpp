#include "path.h"

#include <sstream>

#include <QPainterPath>

#include "helperFunctions.h"
#include "boundingBox.h"
#include "shapeEnums.h"

PathMove::PathMove(char type) { this->type = type; } // initalize pth move with its type

Path::Path(std::string xml, int layer)
{
    init(xml, layer, ShapeType::Path);
}

// parse the "d" attribute for the path and store the moves in the moves vector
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
            moves.back()->coords.push_back(std::stod(attribute));
            cnt++;
            if (cnt == numberOfAttributes.at(moveType))
            {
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

std::string Path::getPersonalXML() const
{
    std::ostringstream buff;
    buff << getShapeTag(shapeType) << " d=\"";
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

QPainterPath Path::generatePathObject() // generate a path object
{
    QPainterPath path;
    for (auto &i : moves)
    {
        if (i->type == 'M')
            path.moveTo(i->coords[0], i->coords[1]);
        else if (i->type == 'L')
            path.lineTo(i->coords[0], i->coords[1]);
        else if (i->type == 'Q')
            path.quadTo(i->coords[0], i->coords[1], i->coords[2], i->coords[3]);
        else if (i->type == 'Z')
            path.closeSubpath();
    }
    return path;
}

void Path::drawShape(QPainter &painter)
{
    painter.drawPath(generatePathObject()); // draw the path
}

void Path::updateBoundingBox()
{
    pathBoundingBox = generatePathObject().boundingRect(); // get boudning box using Qt functions
    double pad = strokeWidth / 2.0;
    pathBoundingBox.adjust(-pad, -pad, pad, pad);
    boundingBox->update(std::pair<double, double>(pathBoundingBox.x(), pathBoundingBox.y()), std::pair<double, double>(pathBoundingBox.x() + pathBoundingBox.width(), pathBoundingBox.y() + pathBoundingBox.height()));
}

bool Path::underMouse(int x, int y)
{
    getLocalMouse(x, y);
    return pathBoundingBox.contains(x, y); // uses QRectF contains function to check if the mouse is inside the bbox
}
