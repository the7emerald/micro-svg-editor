#ifndef HEHETRANSFORM_H
#define HEHETRANSFORM_H

typedef long double ld;

struct HeheTransform
{
    struct translate
    {
        ld x = 0;
        ld y = 0;
    };
    struct scale
    {
        ld x = 1;
        ld y = 1;
    };

    translate translate;
    scale scale;
    HeheTransform();
    void reset();
    void moveTranslate(ld x, ld y);
    void moveScale(ld x, ld y);
};

#endif