#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>
#include <unordered_map>
#include <QColor>
#include <QPainter>
#include <QPainterPath>

typedef long double ld;
#define PRINT(x) std::cout << x << std::endl;

bool isEndline(char c);
bool isSpace(char c);

bool isNumber(std::string s);

void removeEndline(std::string &str);

void removeSpaces(std::string &str);

std::string generateRandomId();

QColor toQColor(const std::string &s);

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
    void init(std::string xml, int layer);

    virtual bool setPropValuePair(std::string propName, std::string propValue);

    virtual void draw(QPainter &painter);

    virtual void print();

    void setId(std::string id) ;
    void setX(ld x) ;
    void setY(ld y) ;
    void setStyle(std::string style);
    void setFill(std::string fill) ;
    void setStroke(std::string stroke);
    void setStrokeWidth(ld strokeWidth) ;
    void setLayer(int layer) ;

    std::string getId() ;
    ld getX();
    ld getY() ;
    std::string getFill() ;
    std::string getStroke() ;
    ld getStrokeWidth();
};

class Circle : public GraphicsObject
{
private:
    ld r;

public:
    Circle(std::string xml, int layer);

    bool setPropValuePair(std::string propName, std::string propValue) override;

    void print() override;

    void draw(QPainter &painter) override;

    void setRadius(ld r);
    ld getRadius();
};

class Rect : public GraphicsObject
{
private:
    ld w, h, rx = 0, ry = 0;

public:
    Rect(std::string xml, int layer);

    bool setPropValuePair(std::string propName, std::string propValue) override;

    void print() override;

    void draw(QPainter &painter) override;

    void setHeight(ld h);
    void setWidth(ld w);
    void setRx(ld rx);
    void setRy(ld ry);
    ld getHeight() ;
    ld getWidth() ;
};

class SVG : public GraphicsObject
{
private:
    ld w, h;

public:
    SVG(std::string xml, int layer);

    bool setPropValuePair(std::string propName, std::string propValue) override;

    void print() override;

    void setHeight(ld h);
    void setWidth(ld w);
    std::pair<ld, ld> getSize() ;
};

    struct PathMove
    {
        char type;
        std::vector<ld> coords;
        PathMove(char type);
        void print();
    };

class Path : public GraphicsObject
{
private:

    std::vector<std::unique_ptr<PathMove>> moves;
    const std::unordered_map<char, int> numAtt = {{'M', 2}, {'Q', 4}, {'L', 2}, {'Z', 0}};

public:
    Path(std::string xml, int layer);

    bool setPropValuePair(std::string propName, std::string propValue) override;

    void print() override;

    void draw(QPainter &painter) override;
};

class Polygon : public GraphicsObject
{
private:
    std::vector<std::pair<ld, ld>> points;

public:
    Polygon(std::string xml, int layer);

    bool setPropValuePair(std::string propName, std::string propValue) override;

    void print() override;

    void draw(QPainter &painter) override;
};

class Text : public GraphicsObject
{
private:
    ld fontSize;
    std::string text;

public:
    Text(std::string xml, std::string textData, int layer);

    bool setPropValuePair(std::string propName, std::string propValue) override;

    void print() override;

    void draw(QPainter &painter) override;

    QString getQString();

    void setFontSize(ld size);
    void setText(std::string text);
};

class Line : public GraphicsObject
{
private:
    ld x1, y1, x2, y2;

public:
    Line(std::string xml, int layer);

    bool setPropValuePair(std::string propName, std::string propValue) override;

    void print() override;

    void draw(QPainter &painter) override;

    void setX1(ld x1) ;
    void setY1(ld y1) ;
    void setX2(ld x2) ;
    void setY2(ld y2) ;
};

std::vector<std::unique_ptr<GraphicsObject>> readSvgXml(const std::string &path, std::pair<ld, ld> &svgSize);

#endif