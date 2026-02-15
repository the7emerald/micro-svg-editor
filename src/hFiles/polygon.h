#ifndef POLYGON_H
#define POLYGON_H

#include "graphicsObject.h"

class Polygon : public GraphicsObject
{
private:
    std::vector<std::pair<double, double>> points;
    double minX=1e9, maxX=-1e9, minY=1e9, maxY=-1e9; //to maintain the boudning box
    std::pair<int,int> mouseStartCreatingCoords;

public:
    Polygon(std::string xml, int layer);
    Polygon(double x, double y, int layer, std::string fill = "#ffffff", std::string stroke = "#000000", double strokeWidth = 1);

    bool setPropValuePair(std::string propName, std::string propValue) override;
    std::string getPersonalXML() const override;
    void drawShape(QPainter &painter) override;
    void updateShapeForRender() override;
    void updateBoundingBox() override;
    bool underMouse(int x, int y) override;
    void creatingObject(int x, int y) override;
};

#endif