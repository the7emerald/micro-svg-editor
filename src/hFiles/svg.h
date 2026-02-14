#ifndef SVG_H
#define SVG_H

#include "graphicsObject.h"

class SVG : public GraphicsObject
{
private:
    ld w, h;

public:
    SVG(std::string xml, int layer);

    bool setPropValuePair(std::string propName, std::string propValue) override;

    void print() const override;

    void setHeight(ld h);
    void setWidth(ld w);
    std::pair<ld, ld> getSize();
};

#endif