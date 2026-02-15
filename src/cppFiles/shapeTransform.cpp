#include "shapeTransform.h"

void ShapeTransform::moveTranslate(double x, double y)
{
    Translate.x += x;
    Translate.y += y;
}
void ShapeTransform::moveScale(double x, double y)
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
