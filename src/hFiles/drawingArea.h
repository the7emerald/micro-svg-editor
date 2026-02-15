#ifndef DCANVAS_H
#define DCANVAS_H

#include <QPainter>
#include <QWidget>
#include <QMouseEvent>

#include "graphicsObject.h"
#include "boundingBox.h"
#include "changesStack.h"
#include "clipboard.h"
#include "shapeEnums.h"

class MainWindow;

enum class CurrentAction
{
    None,
    Creating,
    Moving,
    Scaling
};

class DrawingArea : public QWidget
{
    Q_OBJECT
private:
    std::pair<double, double> size;
    const std::pair<double, double> NEW_SIZE = {1500, 1000};
    int selectedIndex = -1;
    bool isMouseDown = false;
    std::pair<int, int> mouseStartCoord;
    ShapeType creatingShapeEnum = ShapeType::Unknown;
    std::string before = "";
    ChangesStack changesStack;
    std::unique_ptr<ClipBoard> clipBoard;
    CurrentAction currentAction = CurrentAction::None;

    void selectWidget(int x, int y);
    void undoRedoChanges(std::tuple<int, std::string, ChangeType, ShapeType> change);

public:
    std::vector<std::unique_ptr<GraphicsObject>> objects;

    DrawingArea(QWidget *parent);
    bool isValidSelection();
    void deselect();
    void newCanvas();
    void updateFilePath(std::string file);
    std::string getXML();
    void updateCreatingShape(ShapeType shape);
    // setters
    void updateFill(std::string fill);
    void updateStroke(std::string stroke);
    void updateStrokeWidth(double strokeWidth);
    void updateFontSize(double fontSize);
    void updateText(std::string text);
    void updateRx(double rx);
    void updateRy(double ry);
    // getters
    std::string getSelectedFill();
    std::string getSelectedStroke();
    double getSelectedStrokeWidth();
    double getSelectedFontSize();
    std::string getSelectedText();
    double getSelectedRx();
    double getSelectedRy();
    // undo and clip
    void undo();
    void redo();
    void cutObject();
    void copyObject();
    void pasteObject();

protected:
    void paintEvent(QPaintEvent *) override;
    // interactions
    void createShape(int x, int y);
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

signals:
    void shapeSelected(bool selected);
    void rectSelected(bool selected);
    void textSelected(bool selected);
};

#endif