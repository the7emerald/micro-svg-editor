#ifndef SVG_H
#define SVG_H

#include "graphicsObject.h"

class SVG : public GraphicsObject
{
private:
    double w, h;

public:
    SVG(std::string xml, int layer);

    bool setPropValuePair(std::string propName, std::string propValue) override;
    void setHeight(double h);
    void setWidth(double w);
    std::pair<double, double> getSize() const;
};

#endif