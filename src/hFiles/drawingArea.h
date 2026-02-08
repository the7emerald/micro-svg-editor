#ifndef DCANVAS_H
#define DCANVAS_H

#include <QPainter>
#include <QWidget>
#include <QMouseEvent>

#include "graphicsObject.h"
#include "boundingBox.h"

typedef long double ld;

class DrawingArea : public QWidget
{
private:
    std::pair<ld, ld> size;
    void selectWidget(int x, int y);
    int selectedIndex = -1;
    bool isMouseDown = false;
    bool isScaling = false;
    std::pair<int, int> mouseStartCoord;

    bool isValidSelection();

public:
    std::vector<std::unique_ptr<GraphicsObject>> objects;
    DrawingArea(std::string file);

    void updateFilePath(std::string file);
    std::string getXML();

protected:
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
};

#endif