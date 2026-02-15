#include "changesStack.h"

#include "shapeEnums.h"

Change::Change(std::string before, std::string after, int index, ChangeType type, ShapeType shapeType)
{
    this->before = before;
    this->after = after;
    this->index = index;
    this->type = type;
    this->shapeType = shapeType;
}

ChangesStack::ChangesStack() {}

void ChangesStack::addChange(std::string before, std::string after, int index, ChangeType type, ShapeType shapeType)
{
    if (before == after && type == ChangeType::Edit) //avoid redudnat changes
        return;
    undoStack.push(Change(before, after, index, type, shapeType));
    while (!redoStack.empty())
    {
        redoStack.pop();
    }
}

void ChangesStack::clearStacks()
{
    while (!undoStack.empty())
    {
        undoStack.pop();
    }
    while (!redoStack.empty())
    {
        redoStack.pop();
    }
}

std::tuple<int, std::string, ChangeType, ShapeType> ChangesStack::undo()
{
    if (undoStack.empty())
        return {-1, "", ChangeType::None, ShapeType::Unknown};
    Change change = undoStack.top();
    undoStack.pop();
    redoStack.push(change);
    if (change.type == ChangeType::Delete) //invert the change type for undo
        return {change.index, change.before, ChangeType::Create, change.shapeType};
    if (change.type == ChangeType::Create)
        return {change.index, change.before, ChangeType::Delete, change.shapeType};
    return {change.index, change.before, change.type, change.shapeType}; //go to the before state
}

std::tuple<int, std::string, ChangeType, ShapeType> ChangesStack::redo()
{
    if (redoStack.empty())
        return {-1, "", ChangeType::None, ShapeType::Unknown};
    Change change = redoStack.top();
    redoStack.pop();
    undoStack.push(change);
    return {change.index, change.after, change.type, change.shapeType}; //redo means going to the after state
}