#ifndef TOOL_H
#define TOOL_H

#include <QWidget>

typedef long double ld;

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
    QPushButton *textButton = new QPushButton("Text");
    QPushButton *strokeWidthButton = new QPushButton("Stroke Width");
    QPushButton *fontSizeButton = new QPushButton("Font Size");


public:
    ToolBar(QWidget *parent = nullptr, DrawingArea *drawingArea = nullptr);
    void closeCanvas();
    void openCanvas();
    void showShapeEditTools();
    void hideShapeEditTools();
    ld openNumInputDialog(std::string title, std::string labelText, ld defaultValue, ld minVal, ld maxVal);
private slots:
    void fillBtnClicked();
    void strokeBtnClicked();
    void strokeWidthBtnClicked();
    void fontSizeBtnClicked();
    void circleBtnClicked();
    void rectBtnClicked();
    void lineBtnClicked();
    void textBtnClicked();
};

#endif