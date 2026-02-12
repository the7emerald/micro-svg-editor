#ifndef POLYLINE_H
#define POLYLINE_H

#include "graphicsObject.h"

class Polyline : public GraphicsObject
{
private:
    std::vector<std::pair<ld, ld>> points;
    QRectF pathBoundingBox;
    const ld createTolerance=5;

public:
    Polyline(std::string xml, int layer);

    Polyline(ld x, ld y, int layer, std::string fill = "none", std::string stroke = "black", ld strokeWidth = 1);

    bool setPropValuePair(std::string propName, std::string propValue) override;

    void print() override;

    void setShapeTransform() override;

    std::string getPersonalXML() override;

    void drawShape(QPainter &painter) override;

    void setBoundingBox() override;

    bool underMouse(int x, int y) override;

    void creatingObject(int x, int y) override;
};

#endif