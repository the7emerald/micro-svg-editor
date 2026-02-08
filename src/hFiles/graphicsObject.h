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
    std::string fill = "black";
    std::string stroke = "black";
    ld strokeWidth = 1;
    int layer = -1;
    ld selectTolerance = 10;
    ld transformX=0, transformY=0;

public:
    void init(std::string xml, int layer);

    virtual bool setPropValuePair(std::string propName, std::string propValue);

    void draw(QPainter &painter);

    virtual void drawShape(QPainter &painter);

    virtual void print();

    virtual bool underMouse(int x, int y);

    void getLocalMouse(int &x, int &y);

    void paintBoundingBox(QPainter &painter);
    virtual void drawBoundingBox(QPainter &painter);

    virtual void moveObject(int x, int y);

    void setId(std::string id);
    void setX(ld x);
    void setY(ld y);
    void setTransform(std::string propValue);
        void setTransformX(ld x);
    void setTransformY(ld y);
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