#ifndef TOOL_H
#define TOOL_H

#include <QWidget>

class DrawingArea;

class ToolBar : public QWidget
{
private:
    DrawingArea *drawingArea;
    QPushButton *fillButton = new QPushButton("Fill");
    QPushButton *strokeButton = new QPushButton("Stroke");
    QPushButton *circleButton = new QPushButton("Circle");
    QPushButton *rectButton = new QPushButton("Rect");

public:
    ToolBar(QWidget *parent = nullptr, DrawingArea *drawingArea = nullptr);
    void closeCanvas();
    void openCanvas();
private slots:
    void fillBtnClicked();
    void strokeBtnClicked();
    void circleBtnClicked();
    void rectBtnClicked();
};

#endif