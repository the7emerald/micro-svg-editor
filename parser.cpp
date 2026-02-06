#include <fstream>
#include <string>
#include <vector>
#include <iostream>
#include <algorithm>
#include <sstream>
#include <random>
#include <QColor>
#include <QPainter>
#include <QDebug>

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

QColor toQColor(const std::string &s)
{
    return QColor(QString::fromStdString(s));
}

class GraphicsObject
{
protected:
    std::string id = "Default";
    ld x = 0, y = 0;
    std::string fill = "none";
    std::string stroke = "none";
    ld strokeWidth = 1;

public:
    void init(std::string xml)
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
            if (GraphicsObject::setPropValuePair(propName, propValue))
                continue;
            setPropValuePair(propName, propValue);
        }
        if (id == "Default")
            setId(generateRandomId());
        print();
    }

    virtual bool setPropValuePair(std::string propName, std::string propValue)
    {
        if (propName == "id")
            setId(propValue);
        else if (propName == "style")
            setStyle(propValue);
        else if (propName == "fill")
            setFill(propValue);
        else if (propName == "stroke")
            setStroke(propValue);
        else if (propName == "stroke-width")
            setStrokeWidth(std::stold(propValue));
        else
            return false;
        return true;
    }

    virtual void draw(QPainter &painter)
    {
        if (fill != "none")
            painter.setBrush(toQColor(fill));
        else
            painter.setBrush(Qt::NoBrush);

        QPen pen;
        if (stroke != "none")
        {
            pen.setColor(toQColor(stroke));
            pen.setWidthF(strokeWidth);
        }
        else
            pen = Qt::NoPen;
        painter.setPen(pen);
    }

    virtual void print()
    {
        std::cout << "Element ID: " << id << ", X: " << x << ", Y: " << y << ", Fill: " << fill << ", Stroke: " << stroke << ", Stroke Width: " << strokeWidth << std::endl;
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

    std::string getId() { return id; }
    ld getX() { return x; }
    ld getY() { return y; }
    std::string getFill() { return fill; }
    std::string getStroke() { return stroke; }
    ld getStrokeWidth() { return strokeWidth; }
};

class Circle : public GraphicsObject
{
private:
    ld r;

public:
    Circle(std::string xml)
    {
        init(xml);
    }

    bool setPropValuePair(std::string propName, std::string propValue) override
    {
        if (propName == "cx")
            this->setX(std::stold(propValue));
        else if (propName == "cy")
            this->setY(std::stold(propValue));
        else if (propName == "r")
            this->setRadius(std::stold(propValue));
        else
            return false;
        return true;
    }

    void print() override
    {
        GraphicsObject::print();
        std::cout << "Radius: " << this->r << std::endl;
    }

    void draw(QPainter &painter) override
    {
        GraphicsObject::draw(painter);
        qDebug() << "Drawing circle at (" << (double)x << ", " << (double)y << ") with radius " << (double)r;
        painter.drawEllipse(x - r, y - r, 2 * r, 2 * r);
    }

    void setRadius(ld r) { this->r = r; }
    ld getRadius() { return r; }
};

class Rect : public GraphicsObject
{
private:
    ld w, h, rx = 0, ry = 0;

public:
    Rect(std::string xml)
    {
        init(xml);
    }

    bool setPropValuePair(std::string propName, std::string propValue) override
    {
        if (propName == "x")
            setX(std::stold(propValue));
        else if (propName == "y")
            setY(std::stold(propValue));
        else if (propName == "width")
            setWidth(std::stold(propValue));
        else if (propName == "height")
            setHeight(std::stold(propValue));
        else if (propName == "rx")
            setRx(std::stold(propValue));
        else if (propName == "ry")
            setRy(std::stold(propValue));
        else
            return false;
        return true;
    }

    void print() override
    {
        GraphicsObject::print();
        std::cout << "Width: " << w << ", Height: " << h << std::endl;
    }

    void draw(QPainter &painter) override
    {
        GraphicsObject::draw(painter);
        qDebug() << "Drawing rect at (" << (double)x << ", " << (double)y << ") with width " << (double)w << ") with height " << (double)h;
        painter.drawRoundedRect(x, y, w, h, rx, ry);
    }

    void setHeight(ld h) { this->h = h; }
    void setWidth(ld w) { this->w = w; }
    void setRx(ld rx) { this->rx = rx; }
    void setRy(ld ry) { this->ry = ry; }
    ld getHeight() { return h; }
    ld getWidth() { return w; }
};

class SVG : public GraphicsObject
{
private:
    ld w, h;

public:
    SVG(std::string xml)
    {
        init(xml);
    }

    bool setPropValuePair(std::string propName, std::string propValue) override
    {
        if (propName == "width")
            setWidth(std::stold(propValue));
        else if (propName == "height")
            setHeight(std::stold(propValue));
        else
            return false;
        return true;
    }

    void print() override
    {
        std::cout << "Width: " << w << ", Height: " << h << std::endl;
    }

    void setHeight(ld h) { this->h = h; }
    void setWidth(ld w) { this->w = w; }
    std::pair<ld, ld> getSize() { return std::pair<ld, ld>{w, h}; }
};

std::vector<std::unique_ptr<GraphicsObject>> readSvgXml(const std::string &path, std::pair<ld, ld> &svgSize)
{
    std::vector<std::unique_ptr<GraphicsObject>> objects;
    std::ifstream file(path);
    if (!file.is_open())
    {
        return objects;
    }
    std::string line;
    std::string content = "";
    std::stringstream ss(content);
    bool ongoing = false;
    std::string shape = "";
    while (std::getline(file, line))
    {
        if (line.find("<") != line.npos)
        {
            int i = line.find("<");
            while (i < line.size() && line[i] != ' ')
                i++;
            shape = line.substr(line.find("<") + 1, i - line.find("<") - 1);
            if (shape != "circle" && shape != "rect" && shape != "svg")
                continue;
            line.erase(line.find("<"), i - line.find("<"));
            ongoing = true;
        }
        if (shape == "svg" && ongoing && line.find(">") != line.npos)
        {
            ongoing = false;
            line.erase(line.find(">"));
            ss << line;
            svgSize = SVG(ss.str()).getSize();
            ss.str(std::string());
            continue;
        }
        if (ongoing && line.find("/>") != line.npos)
        {
            ongoing = false;
            line.erase(line.find("/>"));
            ss << line;
            if (shape == "circle")
                objects.push_back(std::make_unique<Circle>(ss.str()));
            if (shape == "rect")
                objects.push_back(std::make_unique<Rect>(ss.str()));
            if (shape == "svg")
                svgSize = SVG(ss.str()).getSize();
            ss.str(std::string());
            continue;
        }
        if (ongoing)
            ss << line;
    }
    file.close();

    return objects;
}