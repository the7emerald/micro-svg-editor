#ifndef RECT_H
#define RECT_H

#include "graphicsObject.h"

class Rect : public GraphicsObject
{
private:
    double w, h, rx = -1, ry = -1;
    std::pair<int, int> mouseStartCreatingCoords;

public:
    Rect(std::string xml, int layer);
    Rect(double x, double y, int layer, double w = 0, double h = 0, double rx = 0, double ry = 0, std::string fill = "white", std::string stroke = "black", double strokeWidth = 1);

    bool setPropValuePair(std::string propName, std::string propValue) override;
    std::string getPersonalXML() const override;
    void drawShape(QPainter &painter) override;
    void updateShapeForRender() override;
    void updateBoundingBox() override;
    bool underMouse(int x, int y) override;
    void creatingObject(int x, int y) override;

    void setHeight(double h);
    void setWidth(double w);
    void setRx(double rx);
    void setRy(double ry);

    double getRx() const;
    double getRy() const;
};

#endif