#ifndef LINE_H
#define LINE_H

#include "graphicsObject.h"

class Line : public GraphicsObject
{
private:
    ld x1, y1, x2, y2;
    std::pair<int, int> initalCoords;

public:
    Line(std::string xml, int layer);

    Line(ld x, ld y,int layer, std::string fill = "white", std::string stroke = "black", ld strokeWidth = 5);

    bool setPropValuePair(std::string propName, std::string propValue) override;

    void print() const override;

    void drawShape(QPainter &painter) override;

    void setShapeTransform() override;

    std::string getPersonalXML() const override;

    void setBoundingBox() override;

    bool underMouse(int x, int y) override;

    void creatingObject(int x, int y) override;

    void setX1(ld x1);
    void setY1(ld y1);
    void setX2(ld x2);
    void setY2(ld y2);
};

#endif