#ifndef DCANVAS_H
#define DCANVAS_H

#include <QPainter>
#include <QWidget>

#include "graphicsObject.h"

typedef long double ld;

class DrawingArea : public QWidget
{
private:
    std::pair<ld, ld> size;

public:
    std::vector<std::unique_ptr<GraphicsObject>> objects;
    DrawingArea(std::string file);

    void updateFilePath(std::string file);

protected:
    void paintEvent(QPaintEvent *) override;
};

#endif