#ifndef DCANVAS_H
#define DCANVAS_H

#include <QPainter>
#include <QWidget>
#include <QMouseEvent>

#include "graphicsObject.h"
#include "boundingBox.h"
#include "changeStack.h"

typedef long double ld;

class DrawingArea : public QWidget
{
private:
    std::pair<ld, ld> size;
    const std::pair<ld, ld> NEW_SIZE = {1500, 1000};
    void selectWidget(int x, int y);
    int selectedIndex = -1;
    bool isMouseDown = false;
    bool isScaling = false;
    bool isCreating = false;
    std::pair<int, int> mouseStartCoord;
    std::string creatingShape = "";
    std::string before="";
    ChangesStack changesStack;

public:
    std::vector<std::unique_ptr<GraphicsObject>> objects;
    bool isValidSelection();
    DrawingArea();
    void deselect();
    void newCanvas();
    void updateFilePath(std::string file);
    std::string getXML();
    void updateFill(std::string fill);
    std::string getSelectedFill();
    void updateStroke(std::string stroke);
    std::string getSelectedStroke();
    void createCircle();
    void createRect();
    void undo();
    void redo();

protected:
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
};

#endif