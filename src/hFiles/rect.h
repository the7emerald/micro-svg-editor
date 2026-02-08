#ifndef RECT_H
#define RECT_H

#include "graphicsObject.h"

class Rect : public GraphicsObject
{
private:
    ld w, h, rx = 0, ry = 0;

public:
    Rect(std::string xml, int layer);

    bool setPropValuePair(std::string propName, std::string propValue) override;

    void print() override;

    std::string getPersonalXML() override;

    void drawShape(QPainter &painter) override;

    void setBoundingBox() override;

    bool underMouse(int x, int y) override;

    void setHeight(ld h);
    void setWidth(ld w);
    void setRx(ld rx);
    void setRy(ld ry);
    ld getHeight();
    ld getWidth();
};

#endif