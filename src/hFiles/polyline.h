#ifndef POLYLINE_H
#define POLYLINE_H

#include "graphicsObject.h"

class Polyline : public GraphicsObject
{
private:
    std::vector<std::pair<ld, ld>> points;

public:
    Polyline(std::string xml, int layer);

    bool setPropValuePair(std::string propName, std::string propValue) override;

    void print() override;

    std::string getPersonalXML() override;

    void drawShape(QPainter &painter) override;
};

#endif