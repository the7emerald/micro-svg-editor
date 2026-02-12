#ifndef DCANVAS_H
#define DCANVAS_H

#include <QPainter>
#include <QWidget>
#include <QMouseEvent>

#include "graphicsObject.h"
#include "boundingBox.h"
#include "changeStack.h"

typedef long double ld;
class MainWindow;
class ClipBoard;
class DrawingArea : public QWidget
{
private:
    std::pair<ld, ld> size;
    const std::pair<ld, ld> NEW_SIZE = {1500, 1000};
    void selectWidget(int x, int y);
    void undoRedoChanges(std::tuple < int, std::string, std::string> change);
    int selectedIndex = -1;
    bool isMouseDown = false;
    bool isScaling = false;
    bool isCreating = false;
    std::pair<int, int> mouseStartCoord;
    std::string creatingShape = "";
    std::string before="";
    ChangesStack changesStack;
    MainWindow* mainWindow;
    ClipBoard* clipBoard;

public:
    std::vector<std::unique_ptr<GraphicsObject>> objects;
    bool isValidSelection();
    DrawingArea(MainWindow* mainWindow);
    void deselect();
    void newCanvas();
    void updateFilePath(std::string file);
    std::string getXML();
    void updateFill(std::string fill);
    std::string getSelectedFill();
    void updateStroke(std::string stroke);
    void updateStrokeWidth(double strokeWidth);
    void updateFontSize(double fontSize);
    void updateText(std::string text);
    void updateRx(double rx);
    void updateRy(double ry);
    std::string getSelectedStroke();
    double getSelectedStrokeWidth();
    double getSelectedFontSize();
    std::string getSelectedText();
    double getSelectedRx();
    double getSelectedRy();
    void createCircle();
    void createRect();
    void createLine();
    void createText();
    void createPolyline();
    void createRoundedRect();
    void createPolygon();
    void undo();
    void redo();
    void cutObject();
    void copyObject();
    void pasteObject();

protected:
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void createShape(int x,int y);
};

#endif