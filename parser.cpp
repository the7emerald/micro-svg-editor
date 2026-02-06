#include <fstream>
#include <string>
#include <vector>
#include <iostream>
#include <algorithm>
#include <sstream>
#include <random>

typedef long double ld;
#define PRINT(x) std::cout << x << std::endl;

bool isWhiteSpace(char c) { return c == '\n' || c == ' '; }

void removeWhiteSpaces(std::string &str)
{
    auto it = std::remove_if(str.begin(), str.end(), isWhiteSpace);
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

class GraphicsObject
{
protected:
    std::string id = "Default";
    ld x = 0, y = 0;
    std::string fill = "#000000";
    std::string stroke = "none";
    ld strokeWidth = 1;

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
        removeWhiteSpaces(style);
        std::string property;
        std::stringstream styleBuff(style);
        while (std::getline(styleBuff, property, ';'))
        {
            std::string propName, propValue;
            std::stringstream propBuff(property);
            std::getline(propBuff, propName, ':');
            std::getline(propBuff, propValue, ':');
            if (propName == "fill")
                setFill(propValue);
            if (propName == "stroke-width")
                setStrokeWidth(std::stold(propValue));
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
        int i = 0;
        int start = 0;
        while (i < xml.size())
        {
            start = i;
            while (i < xml.size() && xml[i] != '=')
                i++;

            std::string propName, propValue;
            propName = xml.substr(start, i - start);

            i += 2;
            start = i;
            while (i < xml.size() && xml[i] != '"' && xml[i] != '\'')
                i++;
            propValue = xml.substr(start, i - start);
            i++;
            start = i;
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
        if (this->id == "Default")
            this->setId(generateRandomId());
    }
    void print() override
    {
        GraphicsObject::print();
        std::cout << "Radius: " << this->radius << std::endl;
    }
    void setRadius(ld r) { this->radius = r; }
};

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
        if (line.find("<") != line.npos && line.find("svg") == line.npos)
        {
            int i = line.find("<");
            while (i < line.size() && line[i] != ' ')
                i++;
            std::string shape = line.substr(line.find("<") + 1, i - line.find("<") - 1);
            line.erase(line.find("<"), i - line.find("<"));
            ongoing = true;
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