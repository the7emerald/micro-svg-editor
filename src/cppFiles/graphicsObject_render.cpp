#include "graphicsObject.h"

#include <QPainter>
#include <QPen>
#include <QColor>

#include "helperFunctions.h"
#include "boundingBox.h"

// set styling and render the object on Qt
void GraphicsObject::draw(QPainter &painter)
{
    if (fill != "none")
        painter.setBrush(toQColor(fill));
    else
        painter.setBrush(Qt::NoBrush);

    QPen pen;
    pen.setJoinStyle(Qt::MiterJoin);
    if (stroke != "none")
    {
        pen.setColor(toQColor(stroke));
        pen.setWidthF(strokeWidth);
        pen.setCosmetic(true); // dont scale the pen size with transform scale
    }
    else
        pen = Qt::NoPen;
    painter.setPen(pen);
    painter.save();
    prepareForRender();
    painter.setTransform(transform);
    drawShape(painter);
    painter.restore();
}

// render the corresponding bounding box
void GraphicsObject::paintBoundingBox(QPainter &painter)
{
    boundingBox->draw(painter, *parsedTransform);
}
void GraphicsObject::drawShape(QPainter &painter) {}

// set the transform according to the parsed transform and shape type
void GraphicsObject::prepareForRender()
{
    transform = QTransform(); // default to a new Qtransform
    updateShapeForRender();      // fill in the transform values or edit the point coordinates according to the shape type
    updateBoundingBox();         // set the bounding box according to the shape
}

// set the shape transform according to the parsed transform and shape type -- override in each shape class
void GraphicsObject::updateShapeForRender()
{
    //default --- dont use maths, just use QTransform to scale and move the object while rendering
    transform.translate(parsedTransform->Translate.x, parsedTransform->Translate.y);
    transform.scale(parsedTransform->Scale.x, parsedTransform->Scale.y);
}

// set the bounding box  and shape rendering according to the shape -- override in each shape class
void GraphicsObject::updateBoundingBox() {}