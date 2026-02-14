#include "text.h"
#include "parser.h"
#include "boundingBox.h"
#include "shapeEnums.h"

#include <iostream>
#include <sstream>
#include <QDebug>
#include <QPainterPath>

Text::Text(std::string xml, std::string textData, int layer)
{
    setText(textData);
    init(xml, layer,ShapeType::Text);
}

Text::Text(ld x, ld y, int layer, std::string textData, ld fontSize, std::string fill, std::string stroke, ld strokeWidth)
{
    this->x = x;
    this->y = y;
    this->layer = layer;
    setText(textData);
    this->fill = fill;
    this->stroke = stroke;
    this->strokeWidth = strokeWidth;
    this->fontSize = fontSize;
    setId(generateRandomId());
    print();
    setBoundingBox();
}

void Text::undoRedo(std::string xml)
{
    std::stringstream buff(xml);
    std::string tag, textData;
    std::getline(buff, tag, '>');
    std::getline(buff, textData, '<');
    setText(textData);
    init(xml, layer,ShapeType::Text);
}

bool Text::setPropValuePair(std::string propName, std::string propValue)
{
    if (propName == "font-size")
        this->setFontSize(std::stold(propValue));
    else if (propName == "x")
        setX(std::stold(propValue));
    else if (propName == "y")
        setY(std::stold(propValue));
    else
        return false;
    return true;
}

void Text::print() const
{
    GraphicsObject::print();
    std::cout << "Font size: " << fontSize << std::endl;
}

void Text::drawShape(QPainter &painter)
{
    QFont font = QFont(DEFAULT_FONT.c_str());
    font.setPixelSize(fontSize * CORRECTION_FACTOR);
    painter.setFont(font);
    QPainterPath path;
    path.addText(x, y, painter.font(), getQString()); // to correctly use the fill prop-- else it just goes solid
    qDebug() << "Drawing text at (" << (double)x << ", " << (double)y << ") with size " << (double)fontSize;
    painter.drawPath(path);
    textBoundingBox = path.boundingRect();
    double pad = strokeWidth / 2.0;
    textBoundingBox.adjust(-pad, -pad, pad, pad);
}

void Text::setBoundingBox()
{
    QPainterPath path;
    QFont font = QFont(DEFAULT_FONT.c_str());
    font.setPixelSize(fontSize * CORRECTION_FACTOR);
    path.addText(x, y, font, getQString());
    textBoundingBox = path.boundingRect();
    double pad = strokeWidth / 2.0;
    textBoundingBox.adjust(-pad, -pad, pad, pad);
    boundingBox->update(std::pair<ld, ld>(textBoundingBox.x(), textBoundingBox.y()), std::pair<ld, ld>(textBoundingBox.x() + textBoundingBox.width(), textBoundingBox.y() + textBoundingBox.height()));
}

bool Text::underMouse(int x, int y)
{
    getLocalMouse(x, y);
    return textBoundingBox.contains(x, y);
}

QString Text::getQString()
{
    QString qs = QString::fromUtf8(text.c_str());
    qs.replace("&lt;", "<");
    qs.replace("&gt;", ">");
    return qs;
}

std::string Text::getXML() const
{
    std::ostringstream xmlBuff;
    xmlBuff << "<text id=\"" << id << "\" x=\"" << x << "\" y=\"" << y << "\" font-size=\"" << fontSize << "\" ";
    xmlBuff << getStyleXML() << " ";
    xmlBuff << getTransformXML() << " >" << text << "</text>";
    return xmlBuff.str();
}

void Text::setFontSize(long double size)
{
    fontSize = size;
    setBoundingBox();
}
void Text::setText(std::string text)
{
    removeEndline(text);
    this->text = text;
    setBoundingBox();
}

ld Text::getFontSize() { return fontSize; }
std::string Text::getText() { return text; }