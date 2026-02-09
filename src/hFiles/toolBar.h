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

public:
    ToolBar(QWidget *parent = nullptr, DrawingArea *drawingArea = nullptr);
private slots:
    void fillBtnClicked();
    void strokeBtnClicked();
};

#endif