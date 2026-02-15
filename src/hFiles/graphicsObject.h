#ifndef GOBJECT_H
#define GOBJECT_H

#include <string>
#include <vector>

#include <QPainter>
#include <QTransform>

#include "shapeTransform.h"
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
    const ld SELECT_TOLERANCE = 10;
    QTransform transform = QTransform();
    std::unique_ptr<ShapeTransform> parsedTransform;
    std::unique_ptr<BoundingBox> boundingBox;
    AnchorPoint anchorPoint;
    std::pair<int, int> scalingMouseCoord;
    ShapeType shapeType;
    // transformations
    ld getGlobalLenX(ld x) const;
    ld getGlobalLenY(ld y) const;
    ld getGlobalX(ld x) const;
    ld getGlobalY(ld y) const;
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
    void prepareForRender();
    virtual void updateShapeForRender();
    virtual void updateBoundingBox();
    // serializers
    virtual std::string getXML() const;
    virtual std::string getPersonalXML() const;
    std::string getStyleXML() const;
    std::string getTransformXML() const;
    // atribute parsers
    void setShapeTransform(std::string propValue);
    void setStyle(std::string style);
    // transformations
    void getLocalMouse(int &x, int &y);
    void moveObject(int x, int y);
    virtual void startScaling(int x, int y);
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