#include "heheTransform.h"

void HeheTransform::moveTranslate(ld x, ld y)
{
    translate.x += x;
    translate.y += y;
}
void HeheTransform::moveScale(ld x, ld y)
{
    scale.x *= x;
    scale.y *= y;
}
HeheTransform::HeheTransform(){}

void HeheTransform::reset(){
    translate.x = 0;
    translate.y = 0;
    scale.x = 1;
    scale.y = 1;
}
