#ifndef GOBJECT_H
#define GOBJECT_H

#include <string>
#include <vector>
#include <unordered_map>
#include <QColor>
#include <QPainter>
#include <QPainterPath>
#include <QTransform>
#include "heheTransform.h"

typedef long double ld;

class BoundingBox;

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
    QTransform transform = QTransform();
    HeheTransform parsedTransform;
    BoundingBox *boundingBox = nullptr;
    ld anchorX, anchorY;
    int scaleAnchorX = 1, scaleAnchorY = 1;
    std::pair<int,int> scalingMouseCoord;
    ld getGlobalLenX(ld x);
    ld getGlobalLenY(ld y);
    ld getGlobalX(ld x);
    ld getGlobalY(ld y);

public:
    ~GraphicsObject();
    void init(std::string xml, int layer);

    virtual void undoRedo(std::string xml);

    virtual bool setPropValuePair(std::string propName, std::string propValue);

    void draw(QPainter &painter);

    virtual void drawShape(QPainter &painter);

    virtual void print();

    virtual bool underMouse(int x, int y);
    virtual bool boundingBoxUnderMouse(int x, int y);
    virtual void setShapeTransform();

    virtual void startScaling(int x,int y);

    std::string getStyleXML();
    std::string getTransformXML();
    virtual std::string getXML();
    virtual std::string getPersonalXML();

    void getLocalMouse(int &x, int &y);

    void paintBoundingBox(QPainter &painter);
    virtual void setBoundingBox();

    void moveObject(int x, int y);
    virtual void scaleObject(int x, int y);
    virtual void creatingObject(int x,int y);

    void setId(std::string id);
    void setX(ld x);
    void setY(ld y);
    void setHeheTransform(std::string propValue);
    void setTransform();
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
    int getLayer();
};

#endif