#ifndef CIRCLE_H
#define CIRCLE_H

#include "graphicsObject.h"

class Circle : public GraphicsObject
{
private:
    double r;
    std::pair<int,int> mouseStartCreatingCoords;
    double scalingRadius;

public:
    Circle(std::string xml, int layer);
    Circle(double x, double y, int layer,double r=0, std::string fill = "#ffffff", std::string stroke = "#000000", double strokeWidth = 1);

    bool setPropValuePair(std::string propName, std::string propValue) override;
    void prepareForScaling(int x, int y) override;
    void scaleObject(int x, int y) override;
    std::string getPersonalXML() const override;
    void drawShape(QPainter &painter) override;
    void updateBoundingBox() override;
    bool underMouse(int x, int y) override;
    void creatingObject(int x, int y) override;

    void setRadius(double r);
    double getRadius() const;
};

#endif