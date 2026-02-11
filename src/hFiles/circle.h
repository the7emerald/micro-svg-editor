#ifndef CIRCLE_H
#define CIRCLE_H

#include "graphicsObject.h"

class Circle : public GraphicsObject
{
private:
    ld r;
    std::pair<int,int> initalCoords;

public:
    Circle(std::string xml, int layer);

    Circle(ld x, ld y, int layer,ld r=0, std::string fill = "white", std::string stroke = "black", ld strokeWidth = 1);

    bool setPropValuePair(std::string propName, std::string propValue) override;

    void print() override;

    std::string getPersonalXML() override;

    void drawShape(QPainter &painter) override;

    void setBoundingBox() override;

    bool underMouse(int x, int y) override;

    void creatingObject(int x, int y) override;


    void setRadius(ld r);
    ld getRadius();
};

#endif