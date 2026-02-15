#ifndef TOOL_H
#define TOOL_H

#include <QWidget>
#include <QPushButton>

class DrawingArea;

class ToolBar : public QWidget
{
    Q_OBJECT
private:
    DrawingArea *drawingArea;

    QPushButton *fillButton = new QPushButton("Fill Color");
    QPushButton *fillNoneButton = new QPushButton("Fill None");
    QPushButton *strokeButton = new QPushButton("Stroke Color");
    QPushButton *strokeNoneButton = new QPushButton("Stroke None");
    QPushButton *strokeWidthButton = new QPushButton("Stroke Width");
    QPushButton *fontSizeButton = new QPushButton("Font Size");
    QPushButton *editTextButton = new QPushButton("Edit Text");
    QPushButton *rxButton = new QPushButton("Rx");
    QPushButton *ryButton = new QPushButton("Ry");

    QPushButton *circleButton = new QPushButton("Circle");
    QPushButton *rectButton = new QPushButton("Rect");
    QPushButton *roundedRectButton = new QPushButton("Rounded Rect");
    QPushButton *lineButton = new QPushButton("Line");
    QPushButton *textButton = new QPushButton("Text");
    QPushButton *polylineButton = new QPushButton("Freehand");
    QPushButton *polygonButton = new QPushButton("Hexagon");

    std::vector<QPushButton *> shapeButtons = {circleButton, rectButton, roundedRectButton, lineButton, textButton, polylineButton, polygonButton};
    std::vector<QPushButton *> shapeEditButtons = {fillButton, fillNoneButton, strokeButton, strokeNoneButton, strokeWidthButton, fontSizeButton, editTextButton, rxButton, ryButton};

public:
    ToolBar(QWidget *parent = nullptr, DrawingArea *drawingArea = nullptr);
    ~ToolBar() = default;
    void toggleCanvas(bool toggle);
    void toggleShapeEditTools(bool toggle);

private:
    double openNumInputDialog(std::string title, std::string labelText, double defaultValue, double minVal, double maxVal);
    std::string openStrInputDialog(std::string title, std::string labelText, std::string defaultValue);
    bool isValidCanvas() const;
    bool isValidSelection() const;
    void updateNumDialogProprty(std::function<double()> getCurrValue, std::function<void(double)> updateFunc, std::string title, std::string labelText);

private slots:
    void fillBtnClicked();
    void strokeBtnClicked();
    void editTextBtnClicked();
};

#endif