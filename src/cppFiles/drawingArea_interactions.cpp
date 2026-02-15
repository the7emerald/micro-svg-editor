#include "drawingArea.h"

#include "circle.h"
#include "line.h"
#include "polygon.h"
#include "polyline.h"
#include "rect.h"
#include "text.h"

void DrawingArea::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) // if left mouse click
    {
        // get mouse coords
        int x = event->pos().x();
        int y = event->pos().y();
        if (creatingShapeEnum != ShapeType::Unknown) // create the shape if create mode
            createShape(x, y);
        else
            selectWidget(x, y); // see which widget got clicked
        isMouseDown = true;
        mouseStartCoord = {x, y}; // record the mouse coords
        if (isValidSelection())   // if something got selected
        {
            if (currentAction != CurrentAction::Creating) // if not creating than record the before state for undo redo
                before = (objects[selectedIndex])->getXML();
            emit shapeSelected(true); // enable the shape edit tools in the main window
            emit textSelected(objects[selectedIndex]->getShapeType() == ShapeType::Text);
            emit rectSelected(objects[selectedIndex]->getShapeType() == ShapeType::Rect || objects[selectedIndex]->getShapeType() == ShapeType::RoundedRect);
        }
    }
}

void DrawingArea::mouseMoveEvent(QMouseEvent *event)
{
    if (isMouseDown)
    {
        // get mouse coords
        int x = event->pos().x();
        int y = event->pos().y();
        if (currentAction == CurrentAction::Creating && creatingShapeEnum == ShapeType::Text)
            return;
        if (currentAction == CurrentAction::Creating) // if we are creating then call create function
            objects[selectedIndex]->creatingObject(x, y);
        else if (isValidSelection() && currentAction == CurrentAction::Moving)                           // if valid selection and we moving
            objects[selectedIndex]->moveObject(-mouseStartCoord.first + x, -mouseStartCoord.second + y); // give the delta to the move function
        else if (isValidSelection() && currentAction == CurrentAction::Scaling)                          // if valid selection and we are scaling
            objects[selectedIndex]->scaleObject(x, y);                                                   // send the current coords to the scale function
        mouseStartCoord = {x, y};                                                                        // update mouse coords
        repaint();
    }
}

void DrawingArea::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && isMouseDown) // on mouse release if left button and mouse was down before
    {
        if (isValidSelection()) // if we had something selected then record the after state and add the change to the stack for undo redo
        {
            std::string after = (objects[selectedIndex])->getXML();
            if (currentAction == CurrentAction::Creating)
                before = getShape(creatingShapeEnum);
            changesStack.addChange(before, after, selectedIndex, (currentAction == CurrentAction::Creating) ? ChangeType::Create : ChangeType::Edit, objects[selectedIndex]->getShapeType());
            before = "";
        }
        isMouseDown = false;
        currentAction = CurrentAction::None;
        creatingShapeEnum = ShapeType::Unknown;
    }
}

void DrawingArea::createShape(int x, int y)
{
    if (creatingShapeEnum == ShapeType::Circle)
        objects.push_back(std::make_unique<Circle>(x, y, objects.size()));
    else if (creatingShapeEnum == ShapeType::Rect)
        objects.push_back(std::make_unique<Rect>(x, y, objects.size()));
    else if (creatingShapeEnum == ShapeType::RoundedRect)
        objects.push_back(std::make_unique<Rect>(x, y, objects.size(), 0, 0, 50, 50));
    else if (creatingShapeEnum == ShapeType::Line)
        objects.push_back(std::make_unique<Line>(x, y, objects.size()));
    else if (creatingShapeEnum == ShapeType::Polyline)
        objects.push_back(std::make_unique<Polyline>(x, y, objects.size()));
    else if (creatingShapeEnum == ShapeType::Polygon)
        objects.push_back(std::make_unique<Polygon>(x, y, objects.size()));
    else if (creatingShapeEnum == ShapeType::Text)
        objects.push_back(std::make_unique<Text>(x, y, objects.size()));
    selectedIndex = objects.size() - 1;
    currentAction = CurrentAction::Creating;
    repaint();
}

void DrawingArea::selectWidget(int x, int y)
{
    if (isValidSelection()) // if already something selected then check for bbox hits
    {
        if (objects[selectedIndex]->boundingBoxUnderMouse(x, y)) // bbox hit
        {
            currentAction = CurrentAction::Scaling;          // start scaling
            objects[selectedIndex]->prepareForScaling(x, y); // call the function to prepare for scaling
            return;
        }
    }
    // not valid selection or bbox hits -- check for different shape seeclions
    for (int i = objects.size() - 1; i >= 0; i--)
    {
        if (objects[i]->underMouse(x, y)) // shape got hit
        {
            selectedIndex = i;
            currentAction = CurrentAction::Moving; // start moving
            repaint();
            return;
        }
    }
    deselect(); // nothing got hit -- deselect
    repaint();
}
