#include "changeStack.h"
#include <iostream>
Change::Change(std::string before, std::string after, std::unique_ptr<GraphicsObject> *obj)
{
    this->before = before;
    this->after = after;
    this->obj = obj;
}
ChangesStack::ChangesStack() {}
void ChangesStack::addChange(std::string before, std::string after,  std::unique_ptr<GraphicsObject> * obj)
{
    std::cout<<"aded change"<<std::endl;
    undoStack.push(Change(before,after,obj));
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

std::pair<std::unique_ptr<GraphicsObject> *, std::string> ChangesStack::undo()
{
    if (undoStack.empty())
        return {nullptr,""};
    std::cout<<"undo change"<<std::endl;
    Change change = undoStack.top();
    undoStack.pop();
    redoStack.push(change);
    return {change.obj, change.before};
}

std::pair<std::unique_ptr<GraphicsObject> *, std::string> ChangesStack::redo()
{
    if (redoStack.empty())
        return {nullptr,""};
    std::cout<<"redo change"<<std::endl;
    Change change = redoStack.top();
    redoStack.pop();
    undoStack.push(change);
    return {change.obj, change.after};
}