#ifndef GOBJECT_H
#define GOBJECT_H

#include <string>
#include <vector>

#include <QPainter>
#include <QTransform>

#include "shapeTransform.h"
#include "boundingBox.h"
#include "anchorPoint.h"

enum class ShapeType;

class GraphicsObject
{
protected:
    std::string id = "Default";
    double x = 0, y = 0;
    std::string fill = "#000000";
    std::string stroke = "#000000";
    double strokeWidth = 1;
    int layer = -1;
    const double SELECT_TOLERANCE = 10;
    QTransform transform = QTransform();
    std::unique_ptr<ShapeTransform> parsedTransform;
    std::unique_ptr<BoundingBox> boundingBox;
    AnchorPoint anchorPoint;
    std::pair<int, int> scalingMouseCoord;
    ShapeType shapeType;
    // transformations
    double getGlobalLenX(double x) const;
    double getGlobalLenY(double y) const;
    double getGlobalX(double x) const;
    double getGlobalY(double y) const;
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
    virtual void prepareForScaling(int x, int y);
    virtual void scaleObject(int x, int y);
    virtual void creatingObject(int x, int y);
    virtual bool underMouse(int x, int y);
    virtual bool boundingBoxUnderMouse(int x, int y);
    //general fuctions
    virtual void undoRedo(std::string xml);
    virtual void print() const;
    void setId(std::string id);
    void setX(double x);
    void setY(double y);
    void setFill(std::string fill);
    void setStroke(std::string stroke);
    void setStrokeWidth(double strokeWidth);
    void setLayer(int layer);
    std::string getId() const;
    double getX() const;
    double getY() const;
    std::string getFill() const;
    std::string getStroke() const;
    double getStrokeWidth() const;
    int getLayer() const;
    ShapeType getShapeType() const;
};

#endif