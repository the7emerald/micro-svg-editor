#ifndef ANCHORPOINT_H
#define ANCHORPOINT_H

enum class AnchorType
{
    TopLeft,
    Top,
    TopRight,
    Right,
    BottomRight,
    Bottom,
    BottomLeft,
    Left
};

enum class AnchorScaleValues
{
    Positive = 1,
    Negative = -1,
    Zero = 0
};

struct AnchorSign
{
    AnchorScaleValues scaleX;
    AnchorScaleValues scaleY;
};

struct AnchorPoint
{
    double x{0};
    double y{0};
   AnchorType type;

   AnchorPoint() = default;
   AnchorPoint(double x, double y, AnchorType type) : x(x), y(y), type(type) {};
};

struct AnchorHandle{
    double x;
    double y;
    AnchorPoint point;
    AnchorHandle(double x, double y, double anchorX, double anchorY, AnchorType type) : x(x), y(y), point({anchorX, anchorY, type}) {};
};

AnchorSign getAnchorSign(AnchorType type);

#endif