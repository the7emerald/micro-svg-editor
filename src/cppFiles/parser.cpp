#include "parser.h"

#include <fstream>
#include <sstream>

#include "graphicsObject.h"
#include "circle.h"
#include "rect.h"
#include "svg.h"
#include "path.h"
#include "polygon.h"
#include "text.h"
#include "line.h"
#include "polyline.h"
#include "helperFunctions.h"
#include "shapeEnums.h"

// Function to read SVG XML file and create graphics objects
std::vector<std::unique_ptr<GraphicsObject>> parseSVG(const std::string &path, std::pair<long double, long double> &svgSize)
{
    std::vector<std::unique_ptr<GraphicsObject>> objects;
    std::ifstream file(path);
    if (!file.is_open())
    {
        return objects;
    }
    std::string line;
    std::string shape = "";

    // split the file by '<' to get each tag and its attributes
    while (std::getline(file, line, '<'))
    {
        int i = 0;
        while (i < line.size() && line[i] != ' ' && line[i] != '\n')
            i++;
        shape = line.substr(0, i); // get the shape from the tag
        ShapeType shapeType = getShapeType(shape);
        if (shapeType == ShapeType::Unknown)
            continue; // ignore unrecognized tags
        line.erase(0, i);

        // if shape is svg than get the size of svg and continue to next line as svg tag does not create any graphics object
        if (shapeType == ShapeType::SVG)
        {
            line.erase(line.find(">"));
            svgSize = SVG(line, -1).getSize();
            continue;
        }

        // if shape is text than the text data is present between the opening and closing tag so we need to get that data and pass it to the constructor of Text class
        if (shapeType == ShapeType::Text)
        {
            std::stringstream buff(line);
            std::string tag, textData;
            std::getline(buff, tag, '>');
            std::getline(buff, textData, '>');
            objects.push_back(std::make_unique<Text>(tag, textData, objects.size() + 1));
            continue;
        }

        // remove the closing tag
        line.erase(line.find("/>"));

        // create shapes
        switch (shapeType)
        {
        case ShapeType::Circle:
            objects.push_back(std::make_unique<Circle>(line, objects.size()));
            break;
        case ShapeType::Rect:
            objects.push_back(std::make_unique<Rect>(line, objects.size()));
            break;
        case ShapeType::Path:
            objects.push_back(std::make_unique<Path>(line, objects.size()));
            break;
        case ShapeType::Polygon:
            objects.push_back(std::make_unique<Polygon>(line, objects.size()));
            break;
        case ShapeType::Polyline:
            objects.push_back(std::make_unique<Polyline>(line, objects.size()));
            break;
        case ShapeType::Line:
            objects.push_back(std::make_unique<Line>(line, objects.size()));
            break;
        default:
            break;
        }
    }
    file.close();
    return objects;
}