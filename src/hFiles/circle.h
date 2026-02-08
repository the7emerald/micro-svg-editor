#ifndef CIRCLE_H
#define CIRCLE_H

#include "graphicsObject.h"

class Circle : public GraphicsObject
{
private:
    ld r;

public:
    Circle(std::string xml, int layer);

    bool setPropValuePair(std::string propName, std::string propValue) override;

    void print() override;

    void drawShape(QPainter &painter) override;

    void drawBoundingBox(QPainter &painter) override;

    void moveObject(int x, int y) override;

    bool underMouse(int x, int y) override;

    void setRadius(ld r);
    ld getRadius();
};

#endif