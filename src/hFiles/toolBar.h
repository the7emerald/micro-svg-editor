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
    QPushButton *fillNoneButton = new QPushButton("Fill None");
    QPushButton *strokeButton = new QPushButton("Stroke Color");
    QPushButton *strokeNoneButton = new QPushButton("Stroke None");
    QPushButton *circleButton = new QPushButton("Circle");
    QPushButton *rectButton = new QPushButton("Rect");
    QPushButton *roundedRectButton = new QPushButton("Rounded Rect");
    QPushButton *lineButton = new QPushButton("Line");
    QPushButton *textButton = new QPushButton("Text");
    QPushButton *polylineButton = new QPushButton("Freehand");
    QPushButton *polygonButton = new QPushButton("Hexagon");
    QPushButton *strokeWidthButton = new QPushButton("Stroke Width");
    QPushButton *fontSizeButton = new QPushButton("Font Size");
    QPushButton *editTextButton = new QPushButton("Edit Text");
    QPushButton *rxButton = new QPushButton("Rx");
    QPushButton *ryButton = new QPushButton("Ry");

public:
    ToolBar(QWidget *parent = nullptr, DrawingArea *drawingArea = nullptr);
    void closeCanvas();
    void openCanvas();
    void showShapeEditTools();
    void hideShapeEditTools();
    ld openNumInputDialog(std::string title, std::string labelText, ld defaultValue, ld minVal, ld maxVal);
    std::string openStrInputDialog(std::string title, std::string labelText, std::string defaultValue);

private slots:
    void fillBtnClicked();
    void fillNoneBtnClicked();
    void strokeBtnClicked();
    void strokeNoneBtnClicked();
    void strokeWidthBtnClicked();
    void fontSizeBtnClicked();
    void editTextBtnClicked();
    void rxBtnClicked();
    void ryBtnClicked();
    void circleBtnClicked();
    void rectBtnClicked();
    void lineBtnClicked();
    void textBtnClicked();
    void polygonBtnClicked();
    void polylineBtnClicked();
    void roundedRectBtnClicked();
};

#endif