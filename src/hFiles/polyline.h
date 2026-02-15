#ifndef POLYLINE_H
#define POLYLINE_H

#include "graphicsObject.h"

class Polyline : public GraphicsObject
{
private:
    std::vector<std::pair<ld, ld>> points;
    QRectF pathBoundingBox;
    const ld CREATE_TOLERANCE=5;

public:
    Polyline(std::string xml, int layer);
    Polyline(ld x, ld y, int layer, std::string fill = "none", std::string stroke = "#000000", ld strokeWidth = 1);

    bool setPropValuePair(std::string propName, std::string propValue) override;
    void updateShapeForRender() override;
    std::string getPersonalXML() const override;
    void drawShape(QPainter &painter) override;
    void updateBoundingBox() override;
    bool underMouse(int x, int y) override;
    void creatingObject(int x, int y) override;
};

#endif