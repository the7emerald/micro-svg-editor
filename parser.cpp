#include <fstream>
#include <string>
#include <vector>
#include <iostream>
#include <algorithm>
#include <sstream>

typedef long double ld;
#define PRINT(x) std::cout << x << std::endl;

bool isWhiteSpace(char c) { return c == '\n'; }

void removeWhiteSpaces(std::string &str)
{
    auto it = std::remove_if(str.begin(), str.end(), isWhiteSpace);
    str.erase(it, str.end());
}

class GraphicsObject
{
protected:
    std::string id = "Default";
    ld x, y;
    std::string fill;
    std::string stroke;
    ld strokeWidth;

public:
    virtual void print()
    {
        std::cout << "Element ID: " << this->id << ", X: " << this->x << ", Y: " << this->y << ", Fill: " << this->fill << ", Stroke: " << this->stroke << ", Stroke Width: " << this->strokeWidth << std::endl;
    }
    void setId(std::string id) { this->id = id; }
    void setX(ld x) { this->x = x; }
    void setY(ld y) { this->y = y; }
    void setStyle(std::string style)
    {
        std::string property;
        while (std::getline(std::stringstream(style), property, ';'))
        {
            std::string propName, propValue;
            std::stringstream propBuff(property);
            std::getline(propBuff, propName, ':');
            std::getline(propBuff, propValue, ':');
            if (propName == "fill")
                setFill(propValue);
            if (propName == "stroke-width")
                setStrokeWidth(stol(propValue));
            if (propName == "stroke")
                setStroke(propValue);
        }
    }
    void setFill(std::string fill) { this->fill = fill; }
    void setStroke(std::string stroke) { this->stroke = stroke; }
    void setStrokeWidth(ld strokeWidth) { this->strokeWidth = strokeWidth; }
};

class Circle : public GraphicsObject
{
private:
    ld radius;

public:
    Circle(std::string xml)
    {
        removeWhiteSpaces(xml);
        std::stringstream ss(xml);
        std::string property;
        while (ss >> property)
        {
            std::string propName, propValue;
            std::stringstream propBuff(property);
            std::getline(propBuff, propName, '=');
            std::getline(propBuff, propValue, '=');
            propValue.erase(0, 1);
            propValue.erase(propValue.size() - 1);
            std::cout << "Prop name is " << propName << " and prop value is " << propValue << std::endl;
            if (propName == "id")
                this->setId(propValue);
            if (propName == "cx")
                this->setX(std::stold(propValue));
            if (propName == "cy")
                this->setY(std::stold(propValue));
            if (propName == "r")
                this->setRadius(std::stold(propValue));
            if (propName == "style")
                this->setStyle(propValue);
            if (propName == "fill")
                this->setFill(propValue);
            if (propName == "stroke")
                this->setStroke(propValue);
            if (propName == "stroke-width")
                this->setStrokeWidth(std::stold(propValue));
        }
    }
    void print() override
    {
        GraphicsObject::print();
        std::cout << "Radius: " << this->radius << std::endl;
    }
    void setRadius(ld r) { this->radius = r; }
};

// Circle *getCircle(std::string xml)
// {

//     Circle *circle = new Circle;
//     removeWhiteSpaces(xml);
//     std::stringstream ss(xml);
//     std::string property;
//     while (ss >> property)
//     {
//         std::string propName, propValue;
//         std::stringstream propBuff(property);
//         std::getline(propBuff, propName, '=');
//         std::getline(propBuff, propValue, '=');
//         propValue.erase(0, 1);
//         propValue.erase(propValue.size() - 1);
//         std::cout << "Prop name is " << propName << " and prop value is " << propValue << std::endl;
//         if (propName == "id")
//             circle->setId(propValue);
//         if (propName == "cx")
//             circle->setX(std::stold(propValue));
//         if (propName == "cy")
//             circle->setY(std::stold(propValue));
//         if (propName == "r")
//             circle->setRadius(std::stold(propValue));
//         if (propName == "style")
//             circle->setStyle(propValue);
//         if (propName == "fill")
//             circle->setFill(propValue);
//         if (propName == "stroke")
//             circle->setStroke(propValue);
//         if (propName == "stroke-width")
//             circle->setStrokeWidth(std::stold(propValue));
//     }
//     circle->print();
//     return circle;
// }

bool readSvgXml(const std::string &path)
{
    std::ifstream file(path);
    if (!file.is_open())
    {
        return false;
    }
    std::string line;
    std::string content = "";
    std::stringstream ss(content);
    bool ongoing = false;
    while (std::getline(file, line))
    {
        if (line.find("<circle") != line.npos)
        {
            ongoing = true;
            line.erase(line.find("<circle"), 7);
        }
        if (ongoing && line.find("/>") != line.npos)
        {
            ongoing = false;
            line.erase(line.find("/>"));
            ss << line;
            Circle *newC = new Circle(ss.str());
            newC->print();
            ss.str(std::string());
            continue;
        }
        if (ongoing)
            ss << line;
    }
    file.close();

    return true;
}