#include "text.h"

#include <sstream>

#include <QPainterPath>

#include "helperFunctions.h"
#include "boundingBox.h"
#include "shapeEnums.h"

Text::Text(std::string xml, std::string textData, int layer)
{
    setText(textData);                 // set text data
    init(xml, layer, ShapeType::Text); // initalize the rest of the properties using the xml
}

Text::Text(double x, double y, int layer, std::string textData, double fontSize, std::string fill, std::string stroke, double strokeWidth)
{
    this->x = x;
    this->y = y;
    this->layer = layer;
    this->shapeType = ShapeType::Text;
    setText(textData);
    this->fill = fill;
    this->stroke = stroke;
    this->strokeWidth = strokeWidth;
    this->fontSize = fontSize;
    setId(generateRandomId());
}

void Text::undoRedo(std::string xml) // override undo redo as we also need to set the text data
{
    std::stringstream buff(xml);
    std::string tag, textData;
    std::getline(buff, tag, '>');
    std::getline(buff, textData, '<');
    setText(textData);
    init(xml, layer, ShapeType::Text);
}

bool Text::setPropValuePair(std::string propName, std::string propValue) // get svg attributes
{
    if (propName == "font-size")
        this->setFontSize(std::stod(propValue));
    else if (propName == "x")
        setX(std::stod(propValue));
    else if (propName == "y")
        setY(std::stod(propValue));
    else
        return false;
    return true;
}

void Text::drawShape(QPainter &painter)
{
    QFont font = QFont(DEFAULT_FONT.c_str());        // font style is fixed
    font.setPixelSize(fontSize * CORRECTION_FACTOR); // Qt and svg have different mesasurmeent units and need some approx correction factor
    painter.setFont(font);
    QPainterPath path;                                // render using the path object as the drawText doesnt allow text fill
    path.addText(x, y, painter.font(), getQString()); // to correctly use the fill prop-- else it just goes solid
    painter.drawPath(path);
}

void Text::updateBoundingBox()
{
    QPainterPath path;
    QFont font = QFont(DEFAULT_FONT.c_str());
    font.setPixelSize(fontSize * CORRECTION_FACTOR);
    path.addText(x, y, font, getQString());
    textBoundingBox = path.boundingRect(); // use the bounding box of the path to set the text bounding box as from maths it is tedious
    double pad = strokeWidth / 2.0;
    textBoundingBox.adjust(-pad, -pad, pad, pad); // take into account the stroke width for the bounding box
    boundingBox->update(std::pair<double, double>(textBoundingBox.x(), textBoundingBox.y()), std::pair<double, double>(textBoundingBox.x() + textBoundingBox.width(), textBoundingBox.y() + textBoundingBox.height()));
}

bool Text::underMouse(int x, int y)
{
    getLocalMouse(x, y);
    return textBoundingBox.contains(x, y);
}

QString Text::getQString() const
{
    QString qs = QString::fromUtf8(text.c_str());
    qs.replace("&lt;", "<"); // connversions used by svg to render
    qs.replace("&gt;", ">");
    return qs;
}

std::string Text::getSVGCompatibleText(std::string text) const // replace  < by &lt; and > by &gt;
{
    long pos = 0;
    while ((pos = text.find("<", pos)) != std::string::npos)
    {
        text.replace(pos, 1, "&lt;");
        pos += 4;
    }
    pos = 0;
    while ((pos = text.find(">", pos)) != std::string::npos)
    {
        text.replace(pos, 1, "&gt;");
        pos += 4;
    }
    return text;
}

std::string Text::getXML() const // ovveride whole XML function as it is not general </> tag but a  <> text </> tag
{
    std::ostringstream xmlBuff;
    xmlBuff << "<" << getShapeTag(shapeType) << " id=\"" << id << "\" x=\"" << x << "\" y=\"" << y << "\" font-size=\"" << fontSize << "\" ";
    xmlBuff << getStyleXML() << " ";
    xmlBuff << getTransformXML() << " >" << text << "</text>";
    return xmlBuff.str();
}

void Text::setFontSize(double size) { fontSize = size; }
void Text::setText(std::string text)
{
    removeEndline(text); // svg does that too i.e. ignore whitespaces
    this->text = getSVGCompatibleText(text);
}

double Text::getFontSize() const { return fontSize; }
std::string Text::getText() const { return getQString().toStdString(); }