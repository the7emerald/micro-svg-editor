#ifndef CIRCLE_H
#define CIRCLE_H

#include "graphicsObject.h"

class Circle : public GraphicsObject
{
private:
    ld r;
    std::pair<int,int> initalCoords; //needed for fix aspect ratio scaling
    ld scalingRadius;

public:
    Circle(std::string xml, int layer);
    Circle(ld x, ld y, int layer,ld r=0, std::string fill = "#ffffff", std::string stroke = "#000000", ld strokeWidth = 1);

    bool setPropValuePair(std::string propName, std::string propValue) override;
    void startScaling(int x, int y) override;
    void scaleObject(int x, int y) override;
    std::string getPersonalXML() const override;
    void drawShape(QPainter &painter) override;
    void setBoundingBox() override;
    bool underMouse(int x, int y) override;
    void creatingObject(int x, int y) override;

    void setRadius(ld r);
    ld getRadius() const;
};

#endif