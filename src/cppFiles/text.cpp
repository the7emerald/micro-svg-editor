#include "text.h"
#include "parser.h"

#include <iostream>
#include <QDebug>

Text::Text(std::string xml, std::string textData, int layer)
{
    init(xml, layer);
    setText(textData);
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

void Text::print()
{
    GraphicsObject::print();
    std::cout << "Font size: " << fontSize << std::endl;
}

void Text::draw(QPainter &painter)
{
    GraphicsObject::draw(painter);
    painter.setFont(QFont("Arial", fontSize));
    QPainterPath path;
    path.addText(x, y, painter.font(), getQString()); // to correctly use the fill prop-- else it just goes solid
    qDebug() << "Drawing text at (" << (double)x << ", " << (double)y << ") with size " << (double)fontSize;
    painter.drawPath(path);
    boundingBox = path.boundingRect();
    double pad = strokeWidth / 2.0;
    boundingBox.adjust(-pad, -pad, pad, pad);
}

void Text::showBoundingBox(QPainter &painter)
{
    painter.setBrush(Qt::NoBrush);
    QPen pen;

    pen.setColor(toQColor("grey"));
    pen.setWidthF(1);
    painter.setPen(pen);

    painter.drawRect(boundingBox);
}

bool Text::underMouse(int x, int y)
{
    return boundingBox.contains(x, y);
}

QString Text::getQString()
{
    QString qs = QString::fromUtf8(text.c_str());
    qs.replace("&lt;", "<");
    qs.replace("&gt;", ">");
    return qs;
}

void Text::setFontSize(ld size) { fontSize = size; }
void Text::setText(std::string text)
{
    removeEndline(text);
    this->text = text;
}