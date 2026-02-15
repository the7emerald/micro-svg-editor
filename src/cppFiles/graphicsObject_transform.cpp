#include "graphicsObject.h"

#include "boundingBox.h"
#include "shapeTransform.h"

// move object by dragging the mouse
void GraphicsObject::moveObject(int x, int y)
{
    parsedTransform->moveTranslate(x, y);
}

// intialize the mouse coordinates for scaling
void GraphicsObject::startScaling(int x, int y)
{
    scalingMouseCoord = std::make_pair(x, y);
}

// scale object based on change in mouse coordinates and the inital mouse coordinates
void GraphicsObject::scaleObject(int x, int y)
{
    ld dx = x - scalingMouseCoord.first;
    ld dy = y - scalingMouseCoord.second;
    startScaling(x, y);
    x = dx;
    y = dy;
    x *= static_cast<int>(getAnchorSign(anchorPoint.type).scaleX);
    y *= static_cast<int>(getAnchorSign(anchorPoint.type).scaleY);
    ld currW = parsedTransform->Scale.x * (boundingBox->getX2() - boundingBox->getX1());
    ld currH = parsedTransform->Scale.y * (boundingBox->getY2() - boundingBox->getY1());
    ld newWidth = currW + x;
    ld newHeight = currH + y;
    if (newWidth <= 1 || newHeight <= 1) //ensure that the new values dont go to small or to zero as then the scaleX for the next time would just need to shoot up to infinity
        return;
    ld scaleX = newWidth / currW;
    ld scaleY = newHeight / currH;

    parsedTransform->Translate.x += anchorPoint.x * (1 - scaleX) * parsedTransform->Scale.x;
    parsedTransform->Translate.y += anchorPoint.y * (1 - scaleY) * parsedTransform->Scale.y;

    parsedTransform->moveScale(scaleX, scaleY);
}

// convert mouse coordinates to local coordinates by applying inverse of the transformations to the mouse coordinates
void GraphicsObject::getLocalMouse(int &x, int &y)
{
    x = (x - parsedTransform->Translate.x) / parsedTransform->Scale.x;
    y = (y - parsedTransform->Translate.y) / parsedTransform->Scale.y;
}

// check if mouse is over the shape -- override in each shape class
bool GraphicsObject::underMouse(int x, int y) { return false; }

// get global coordinates by applying transformations to local coordinates
ld GraphicsObject::getGlobalX(ld x) const { return x * parsedTransform->Scale.x + parsedTransform->Translate.x; }
ld GraphicsObject::getGlobalY(ld y) const { return y * parsedTransform->Scale.y + parsedTransform->Translate.y; }
ld GraphicsObject::getGlobalLenX(ld x) const { return x * parsedTransform->Scale.x; }
ld GraphicsObject::getGlobalLenY(ld y) const { return y * parsedTransform->Scale.y; }

// creating object by dragging the mouse -- override in each shape class
void GraphicsObject::creatingObject(int x, int y) {}

// check if mouse is over bounding box
bool GraphicsObject::boundingBoxUnderMouse(int x, int y)
{
    getLocalMouse(x, y);
    return boundingBox->underMouse(x, y, anchorPoint);
}