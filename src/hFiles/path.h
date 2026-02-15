#ifndef PATH_H
#define PATH_H

#include "graphicsObject.h"

struct PathMove
{
    char type;
    std::vector<double> coords;

    PathMove(char type);
};

class Path : public GraphicsObject
{
private:
    std::vector<std::unique_ptr<PathMove>> moves;
    const std::unordered_map<char, int> numberOfAttributes = {{'M', 2}, {'Q', 4}, {'L', 2}, {'Z', 0}}; //only these cmds are supported
    QRectF pathBoundingBox;
    QPainterPath generatePathObject();

public:
    Path(std::string xml, int layer);

    bool setPropValuePair(std::string propName, std::string propValue) override;
    std::string getPersonalXML() const override;
    void drawShape(QPainter &painter) override;
    void updateBoundingBox() override;
    bool underMouse(int x, int y) override;
};

#endif