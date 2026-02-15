#ifndef SHAPETRANSFORM_H
#define SHAPETRANSFORM_H

typedef long double ld;

struct ShapeTransform
{
    struct Translate
    {
        ld x {0};
        ld y {0};
    };
    struct Scale
    {
        ld x {1};
        ld y {1};
    };

    Translate Translate;
    Scale Scale;

    ShapeTransform();
    
    void reset();
    void moveTranslate(ld x, ld y);
    void moveScale(ld x, ld y);
};

#endif