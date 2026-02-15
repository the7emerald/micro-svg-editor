#ifndef TEXT_H
#define TEXT_H

#include "graphicsObject.h"

class Text : public GraphicsObject
{
private:
    double fontSize = 16;
    std::string text;
    QRectF textBoundingBox;
    const double CORRECTION_FACTOR=0.82; //for serif
    const std::string DEFAULT_FONT = "Serif";
    std::string getSVGCompatibleText (std::string text) const;
    QString getQString() const;

public:
    Text(std::string xml, std::string textData, int layer);
    Text(double x, double y, int layer, std::string textData="New Text",double fontSize=50 ,std::string fill="#ffffff", std::string stroke="#000000", double strokeWidth=1);
    
    bool setPropValuePair(std::string propName, std::string propValue) override;
    void undoRedo(std::string xml) override;
    void drawShape(QPainter &painter) override;
    void updateBoundingBox() override;
    bool underMouse(int x, int y) override;
    
    std::string getXML() const override;
    double getFontSize() const;
    std::string getText() const;
    
    void setFontSize(double size);
    void setText(std::string text);
};

#endif