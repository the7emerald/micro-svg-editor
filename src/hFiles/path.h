#ifndef PATH_H
#define PATH_H

#include "graphicsObject.h"

struct PathMove
{
    char type;
    std::vector<ld> coords;
    PathMove(char type);
    void print();
};

class Path : public GraphicsObject
{
private:
    std::vector<std::unique_ptr<PathMove>> moves;
    const std::unordered_map<char, int> numAtt = {{'M', 2}, {'Q', 4}, {'L', 2}, {'Z', 0}};
    QRectF boundingBox;

public:
    Path(std::string xml, int layer);

    bool setPropValuePair(std::string propName, std::string propValue) override;

    void print() override;

    void drawShape(QPainter &painter) override;

    void drawBoundingBox(QPainter &painter) override;

    // void moveObject(int x, int y) override;

    bool underMouse(int x, int y) override;
};

#endif