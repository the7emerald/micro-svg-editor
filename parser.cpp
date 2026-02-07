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

typedef long double ld;
#define PRINT(x) std::cout << x << std::endl;

bool isEndline(char c) { return c == '\n'; }
bool isSpace(char c) { return c == ' '; }

bool isNumber(std::string s)
{
    try
    {
        ld _ = std::stold(s);
        PRINT(_);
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

class GraphicsObject
{
protected:
    std::string id = "Default";
    ld x = 0, y = 0;
    std::string fill = "none";
    std::string stroke = "none";
    ld strokeWidth = 1;
    int layer = -1;

public:
    void init(std::string xml, int layer)
    {
        this->layer = layer;
        removeEndline(xml);
        int i = 0;
        int start = 0;
        while (i < xml.size())
        {
            while (i < xml.size() && xml[i] == ' ')
                i++;
            start = i;
            while (i < xml.size() && xml[i] != '=' && xml[i] != ' ')
                i++;
            if (i == xml.size()) // no spaces for propValue:error
                break;
            std::string propName, propValue;
            propName = xml.substr(start, i - start);

            while (i < xml.size() && xml[i] == ' ')
                i++;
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
        removeEndline(style);
        removeSpaces(style);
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
    void setLayer(int layer) { this->layer = layer; }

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
    Circle(std::string xml, int layer)
    {
        init(xml, layer);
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
    Rect(std::string xml, int layer)
    {
        init(xml, layer);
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
        std::cout << "Width: " << w << ", Height: " << h << ", Rx: " << rx << ", Ry: " << ry << std::endl;
    }

    void draw(QPainter &painter) override
    {
        GraphicsObject::draw(painter);
        qDebug() << "Drawing rect at (" << (double)x << ", " << (double)y << ") with width " << (double)w << ") with height " << (double)h;
        painter.drawRoundedRect(x, y, w, h, rx, ry);
    }

    void setHeight(ld h) { this->h = h; }
    void setWidth(ld w) { this->w = w; }
    void setRx(ld rx)
    {
        this->rx = rx;
        if (ry == 0)
            ry = rx;
    }
    void setRy(ld ry)
    {
        this->ry = ry;
        if (rx == 0)
            rx = ry;
    }
    ld getHeight() { return h; }
    ld getWidth() { return w; }
};

class SVG : public GraphicsObject
{
private:
    ld w, h;

public:
    SVG(std::string xml, int layer)
    {
        init(xml, layer);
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

class Path : public GraphicsObject
{
private:
    struct PathMove
    {
        char type;
        std::vector<ld> coords;
        PathMove(char type)
        {
            this->type = type;
        }
        void print()
        {
            std::cout << type << " ";
            for (auto i : coords)
                std::cout << i << " ";
            std::cout << std::endl;
        }
    };

    std::vector<std::unique_ptr<PathMove>> moves;
    const std::unordered_map<char, int> numAtt = {{'M', 2}, {'Q', 4}, {'L', 2}, {'Z', 0}};

public:
    Path(std::string xml, int layer)
    {
        init(xml, layer);
    }

    bool setPropValuePair(std::string propName, std::string propValue) override
    {
        if (propName != "d")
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
            PRINT(attribute);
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

    void print() override
    {
        GraphicsObject::print();
        std::cout << "I am a path" << std::endl;
    }

    void draw(QPainter &painter) override
    {
        GraphicsObject::draw(painter);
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
    }
};

class Polygon : public GraphicsObject
{
private:
    std::vector<std::pair<ld, ld>> points;

public:
    Polygon(std::string xml, int layer)
    {
        init(xml, layer);
    }

    bool setPropValuePair(std::string propName, std::string propValue) override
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
            PRINT(attribute);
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

    void print() override
    {
        GraphicsObject::print();
        std::cout << "I am a polygon" << std::endl;
    }

    void draw(QPainter &painter) override
    {
        GraphicsObject::draw(painter);
        qDebug() << "Drawing polygon at";
        QPolygon polygon;
        for (auto &i : points)
        {
            polygon << QPoint(i.first, i.second);
        }
        painter.drawPolygon(polygon);
    }
};

class Text : public GraphicsObject
{
private:
    ld fontSize;
    std::string text;

public:
    Text(std::string xml, std::string textData, int layer)
    {
        init(xml, layer);
        setText(textData);
    }

    bool setPropValuePair(std::string propName, std::string propValue) override
    {
        if (propName == "font-size")
            this->setFontSize(std::stold(propValue));
        else if (propName == "x")
            setX(std::stold(propValue));
        else if (propName == "y")
            setY(std::stold(propValue));
        else
            return false;
        return true;
    }

    void print() override
    {
        GraphicsObject::print();
        std::cout << "Font size: " << fontSize << std::endl;
    }

    void draw(QPainter &painter) override
    {
        GraphicsObject::draw(painter);
        painter.setFont(QFont("Arial", fontSize));
        QPainterPath path;
        path.addText(x, y, painter.font(), getQString()); // to correctly use the fill prop-- else it just goes solid
        qDebug() << "Drawing text at (" << (double)x << ", " << (double)y << ") with size " << (double)fontSize;
        painter.drawPath(path);
    }

    QString getQString()
    {
        QString qs = QString::fromUtf8(text.c_str());
        qs.replace("&lt;", "<");
        qs.replace("&gt;", ">");
        return qs;
    }

    void setFontSize(ld size) { fontSize = size; }
    void setText(std::string text)
    {
        removeEndline(text);
        this->text = text;
    }
};

class Line : public GraphicsObject
{
private:
    ld x1, y1, x2, y2;

public:
    Line(std::string xml, int layer)
    {
        init(xml, layer);
    }

    bool setPropValuePair(std::string propName, std::string propValue) override
    {
        if (propName == "x1")
            setX1(std::stold(propValue));
        else if (propName == "y1")
            setY1(std::stold(propValue));
        else if (propName == "x2")
            setX2(std::stold(propValue));
        else if (propName == "y2")
            setY2(std::stold(propValue));
        else
            return false;
        return true;
    }

    void print() override
    {
        GraphicsObject::print();
        std::cout << "x1: " << x1 << ", y1: " << y1 << ", x2: " << x2 << ", y2: " << y2 << std::endl;
    }

    void draw(QPainter &painter) override
    {
        GraphicsObject::draw(painter);
        qDebug() << "Drawing line from (" << (double)x1 << ", " << (double)y1 << ") to (" << (double)x2 << ", " << (double)y2 << ")";
        painter.drawLine(x1, y1, x2, y2);
    }

    void setX1(ld x1) { this->x1 = x1; }
    void setY1(ld y1) { this->y1 = y1; }
    void setX2(ld x2) { this->x2 = x2; }
    void setY2(ld y2) { this->y2 = y2; }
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
    std::string shape = "";

    while (std::getline(file, line, '<'))
    {
        int i = 0;
        while (i < line.size() && line[i] != ' ' && line[i] != '\n')
            i++;
        shape = line.substr(0, i);
        if (shape != "circle" && shape != "rect" && shape != "svg" && shape != "path" && shape != "polygon" && shape != "text" && shape != "line")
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
        if (shape == "line")
            objects.push_back(std::make_unique<Line>(line, objects.size() + 1));
    }
    file.close();

    return objects;
}

// line count