#include "graphicsObject.h"

#include "boundingBox.h"
#include "heheTransform.h"


void GraphicsObject::moveObject(int x, int y)
{
    parsedTransform->moveTranslate(x, y);
}

void GraphicsObject::startScaling(int x, int y)
{
    scalingMouseCoord = std::make_pair(x, y);
}

void GraphicsObject::scaleObject(int x, int y)
{
    ld dx = x - scalingMouseCoord.first;
    ld dy = y - scalingMouseCoord.second;
    startScaling(x, y);
    x = dx;
    y = dy;
    x *= anchorPoint.scaleX;
    y *= anchorPoint.scaleY;
    ld currW = parsedTransform->scale.x * (boundingBox->getX2() - boundingBox->getX1());
    ld currH = parsedTransform->scale.y * (boundingBox->getY2() - boundingBox->getY1());
    ld newWidth = currW + x;
    ld newHeight = currH + y;
    if (newWidth <= 0 || newHeight <= 0)
        return;
    ld scaleX = newWidth / currW;
    ld scaleY = newHeight / currH;

    parsedTransform->translate.x += anchorPoint.x * (1 - scaleX) * parsedTransform->scale.x;
    parsedTransform->translate.y += anchorPoint.y * (1 - scaleY) * parsedTransform->scale.y;

    parsedTransform->moveScale(scaleX, scaleY);
}

void GraphicsObject::getLocalMouse(int &x, int &y)
{
    x = (x - parsedTransform->translate.x) / parsedTransform->scale.x;
    y = (y - parsedTransform->translate.y) / parsedTransform->scale.y;
}

bool GraphicsObject::underMouse(int x, int y) { return false; }

ld GraphicsObject::getGlobalX(ld x) { return x * parsedTransform->scale.x + parsedTransform->translate.x; }
ld GraphicsObject::getGlobalY(ld y) { return y * parsedTransform->scale.y + parsedTransform->translate.y; }
ld GraphicsObject::getGlobalLenX(ld x) { return x * parsedTransform->scale.x; }
ld GraphicsObject::getGlobalLenY(ld y) { return y * parsedTransform->scale.y; }

void GraphicsObject::setTransform()
{
    transform = QTransform();
    setShapeTransform();
    setBoundingBox();
}

void GraphicsObject::setShapeTransform()
{
    transform.translate(parsedTransform->translate.x, parsedTransform->translate.y);
    transform.scale(parsedTransform->scale.x, parsedTransform->scale.y);
}

//set the bounding box  and shape rendering according to the shape -- override in each shape class
void GraphicsObject::setBoundingBox() {}

//creating object by dragging the mouse -- override in each shape class
void GraphicsObject::creatingObject(int x, int y) {}

//check if over bounding box
bool GraphicsObject::boundingBoxUnderMouse(int x, int y)
{
    getLocalMouse(x, y);
    return boundingBox->underMouse(x, y, anchorPoint);
}