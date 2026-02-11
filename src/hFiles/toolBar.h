#ifndef TOOL_H
#define TOOL_H

#include <QWidget>
#include <QDoubleSpinBox>

class DrawingArea;

class ToolBar : public QWidget
{
private:
    DrawingArea *drawingArea;
    QPushButton *fillButton = new QPushButton("Fill Color");
    QPushButton *strokeButton = new QPushButton("Stroke Color");
    QPushButton *circleButton = new QPushButton("Circle");
    QPushButton *rectButton = new QPushButton("Rect");
    QPushButton *lineButton = new QPushButton("Line");
    QDoubleSpinBox *strokeWidthInput = new QDoubleSpinBox(this);

public:
    ToolBar(QWidget *parent = nullptr, DrawingArea *drawingArea = nullptr);
    void closeCanvas();
    void openCanvas();
    void showShapeEditTools(double currStrokeWidth);
    void hideShapeEditTools();
private slots:
    void fillBtnClicked();
    void strokeBtnClicked();
    void strokeWidthUpdated(double newWidth);
    void circleBtnClicked();
    void rectBtnClicked();
    void lineBtnClicked();
};

#endif