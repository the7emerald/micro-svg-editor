#include "shapeTransform.h"

void ShapeTransform::moveTranslate(ld x, ld y)
{
    Translate.x += x;
    Translate.y += y;
}
void ShapeTransform::moveScale(ld x, ld y)
{
    Scale.x *= x;
    Scale.y *= y;
}
ShapeTransform::ShapeTransform(){}

void ShapeTransform::reset(){
    Translate.x = 0;
    Translate.y = 0;
    Scale.x = 1;
    Scale.y = 1;
}
