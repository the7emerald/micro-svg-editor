#ifndef SHAPETRANSFORM_H
#define SHAPETRANSFORM_H

struct ShapeTransform
{
    struct Translate
    {
        double x {0};
        double y {0};
    };
    struct Scale
    {
        double x {1};
        double y {1};
    };

    Translate Translate;
    Scale Scale;

    ShapeTransform();
    
    void reset();
    void moveTranslate(double x, double y);
    void moveScale(double x, double y);
};

#endif