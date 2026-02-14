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
#include "boundingBox.h"

typedef long double ld;

struct AnchorPoint
{
    ld x;
    ld y;
    int scaleX;
    int scaleY;
};
enum class ShapeType;

class GraphicsObject
{
protected:
    std::string id = "Default";
    ld x = 0, y = 0;
    std::string fill = "#000000";
    std::string stroke = "#000000";
    ld strokeWidth = 1;
    int layer = -1;
    const ld selectTolerance = 10;
    QTransform transform = QTransform();
    std::unique_ptr<HeheTransform> parsedTransform;
    std::unique_ptr<BoundingBox> boundingBox;
    AnchorPoint anchorPoint;
    std::pair<int, int> scalingMouseCoord;
    ShapeType shapeType;
    // transformations
    ld getGlobalLenX(ld x);
    ld getGlobalLenY(ld y);
    ld getGlobalX(ld x);
    ld getGlobalY(ld y);
    // renderers
    virtual void drawShape(QPainter &painter);

public:
    GraphicsObject();
    ~GraphicsObject()=default;
    // parser
    void init(std::string xml, int layer, ShapeType shapeType);
    virtual bool setPropValuePair(std::string propName, std::string propValue);
    // renderer
    void draw(QPainter &painter);
    void paintBoundingBox(QPainter &painter);
    // serializers
    virtual std::string getXML() const;
    virtual std::string getPersonalXML() const;
    std::string getStyleXML() const;
    std::string getTransformXML() const;
    // atribute parsers
    void setHeheTransform(std::string propValue);
    void setStyle(std::string style);
    // transformations
    void getLocalMouse(int &x, int &y);
    void moveObject(int x, int y);
    void setTransform();
    virtual void setShapeTransform();
    virtual void startScaling(int x, int y);
    virtual void setBoundingBox();
    virtual void scaleObject(int x, int y);
    virtual void creatingObject(int x, int y);
    virtual bool underMouse(int x, int y);
    virtual bool boundingBoxUnderMouse(int x, int y);
    //general fuctions
    virtual void undoRedo(std::string xml);
    virtual void print() const;
    void setId(std::string id);
    void setX(ld x);
    void setY(ld y);
    void setFill(std::string fill);
    void setStroke(std::string stroke);
    void setStrokeWidth(ld strokeWidth);
    void setLayer(int layer);
    std::string getId() const;
    ld getX() const;
    ld getY() const;
    std::string getFill() const;
    std::string getStroke() const;
    ld getStrokeWidth() const;
    int getLayer() const;
};

#endif