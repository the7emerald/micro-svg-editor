#ifndef RECT_H
#define RECT_H

#include "graphicsObject.h"

class Rect : public GraphicsObject
{
private:
    ld w, h, rx = 0, ry = 0;
    std::pair<int, int> initalCoords;

public:
    Rect(std::string xml, int layer);
    Rect(ld x, ld y, int layer, ld w = 0, ld h = 0, ld rx = 0, ld ry = 0, std::string fill = "white", std::string stroke = "black", ld strokeWidth = 1);

    bool setPropValuePair(std::string propName, std::string propValue) override;

    void print() const override;

    std::string getPersonalXML() const override;

    void drawShape(QPainter &painter) override;

    void setShapeTransform() override;

    void setBoundingBox() override;

    bool underMouse(int x, int y) override;

    void creatingObject(int x, int y) override;

    void setHeight(ld h);
    void setWidth(ld w);
    void setRx(ld rx);
    void setRy(ld ry);
    ld getHeight();
    ld getWidth();
    ld getRx();
    ld getRy();
};

#endif