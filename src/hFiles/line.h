#ifndef LINE_H
#define LINE_H

#include "graphicsObject.h"

class Line : public GraphicsObject
{
private:
    double x1, y1, x2, y2;
    std::pair<int, int> mouseStartCreatingCoords;

public:
    Line(std::string xml, int layer);
    Line(double x, double y, int layer, std::string fill = "#ffffff", std::string stroke = "#000000", double strokeWidth = 5);

    bool setPropValuePair(std::string propName, std::string propValue) override;
    void drawShape(QPainter &painter) override;
    void updateShapeForRender() override;
    std::string getPersonalXML() const override;
    void updateBoundingBox() override;
    bool underMouse(int x, int y) override;
    void creatingObject(int x, int y) override;

    void setX1(double x1);
    void setY1(double y1);
    void setX2(double x2);
    void setY2(double y2);
};

#endif