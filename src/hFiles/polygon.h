#ifndef POLYGON_H
#define POLYGON_H

#include "graphicsObject.h"

class Polygon : public GraphicsObject
{
private:
    std::vector<std::pair<ld, ld>> points;

public:
    Polygon(std::string xml, int layer);

    bool setPropValuePair(std::string propName, std::string propValue) override;

    void print() override;

    std::string getPersonalXML() override;

    void drawShape(QPainter &painter) override;
};

#endif