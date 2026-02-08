#include <fstream>
#include <string>
#include <vector>
#include <iostream>
#include <algorithm>
#include <sstream>
#include <random>
#include <unordered_map>
#include <QColor>
#include <QPainter>
#include <QPainterPath>
#include <QDebug>

#include "parser.h"
#include "graphicsObject.h"
#include "circle.h"
#include "rect.h"
#include "svg.h"
#include "path.h"
#include "polygon.h"
#include "text.h"
#include "line.h"
#include "polyline.h"
typedef long double ld;

bool isEndline(char c) { return c == '\n'; }
bool isSpace(char c) { return c == ' '; }

bool isNumber(std::string s)
{
    try
    {
        ld _ = std::stold(s);
        return true;
    }
    catch (...)
    {
        return false;
    }
}

void removeEndline(std::string &str)
{
    auto it = std::remove_if(str.begin(), str.end(), isEndline);
    str.erase(it, str.end());
}

void removeSpaces(std::string &str)
{
    auto it = std::remove_if(str.begin(), str.end(), isSpace);
    str.erase(it, str.end());
}

std::string generateRandomId()
{
    static std::mt19937_64 rng(std::random_device{}());  // get random number generator with seed from the system
    static std::uniform_int_distribution<uint64_t> dist; // convert the bits from rng into a value in the range [0, 2^64 - 1]
    uint64_t randomValue = dist(rng);                    // get a random value
    std::ostringstream ss;
    ss << "id_";
    ss << std::hex << randomValue; // convert to hexa and append to id_
    return ss.str();
}

QColor toQColor(const std::string &s)
{
    return QColor(QString::fromStdString(s));
}

std::vector<std::unique_ptr<GraphicsObject>> readSvgXml(const std::string &path, std::pair<ld, ld> &svgSize)
{
    std::vector<std::unique_ptr<GraphicsObject>> objects;
    std::ifstream file(path);
    if (!file.is_open())
    {
        return objects;
    }
    std::string line;
    std::string shape = "";

    while (std::getline(file, line, '<'))
    {
        int i = 0;
        while (i < line.size() && line[i] != ' ' && line[i] != '\n')
            i++;
        shape = line.substr(0, i);
        if (shape != "circle" && shape != "rect" && shape != "svg" && shape != "path" && shape != "polygon" && shape != "text" && shape != "line" && shape!="polyline")
            continue;
        line.erase(0, i);

        if (shape == "svg")
        {
            line.erase(line.find(">"));
            svgSize = SVG(line, -1).getSize();
            continue;
        }
        if (shape == "text")
        {
            std::stringstream buff(line);
            std::string tag, textData;
            std::getline(buff, tag, '>');
            std::getline(buff, textData, '>');
            objects.push_back(std::make_unique<Text>(tag, textData, objects.size() + 1));
            continue;
        }
        line.erase(line.find("/>"));
        if (shape == "circle")
            objects.push_back(std::make_unique<Circle>(line, objects.size() + 1));
        if (shape == "rect")
            objects.push_back(std::make_unique<Rect>(line, objects.size() + 1));
        if (shape == "path")
            objects.push_back(std::make_unique<Path>(line, objects.size() + 1));
        if (shape == "polygon")
            objects.push_back(std::make_unique<Polygon>(line, objects.size() + 1));
        if (shape == "polyline")
            objects.push_back(std::make_unique<Polyline>(line, objects.size() + 1));
        if (shape == "line")
            objects.push_back(std::make_unique<Line>(line, objects.size() + 1));
    }
    file.close();

    return objects;
}