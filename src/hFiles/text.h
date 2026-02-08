#ifndef TEXT_H
#define TEXT_H

#include "graphicsObject.h"

class Text : public GraphicsObject
{
private:
    long double fontSize;
    std::string text;
    QRectF textBoundingBox;

public:
    Text(std::string xml, std::string textData, int layer);

    bool setPropValuePair(std::string propName, std::string propValue) override;

    void print() override;

    void drawShape(QPainter &painter) override;
    void setBoundingBox() override;
    bool underMouse(int x, int y) override;

    std::string getXML() override;

    QString getQString();

    void setFontSize(long double size);
    void setText(std::string text);
};

#endif