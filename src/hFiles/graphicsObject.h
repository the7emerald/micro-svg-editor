#ifndef GOBJECT_H
#define GOBJECT_H

#include <string>
#include <vector>
#include <unordered_map>
#include <QColor>
#include <QPainter>
#include <QPainterPath>

typedef long double ld;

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

    void setId(std::string id);
    void setX(ld x);
    void setY(ld y);
    void setStyle(std::string style);
    void setFill(std::string fill);
    void setStroke(std::string stroke);
    void setStrokeWidth(ld strokeWidth);
    void setLayer(int layer);

    std::string getId();
    ld getX();
    ld getY();
    std::string getFill();
    std::string getStroke();
    ld getStrokeWidth();
};

#endif