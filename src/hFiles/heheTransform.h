#ifndef HEHETRANSFORM_H
#define HEHETRANSFORM_H

typedef long double ld;

struct HeheTransform
{
    struct translate
    {
        ld x;
        ld y;
    };
    struct scale
    {
        ld x;
        ld y;
    };

    translate translate;
    scale scale;
    HeheTransform();
    void moveTranslate(ld x, ld y);
    void moveScale(ld x, ld y);
};

#endif