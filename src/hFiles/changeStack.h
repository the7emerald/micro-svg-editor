#ifndef CHANGESSTACK_H
#define CHANGESSTACK_H

#include <stack>
#include <string>
#include "graphicsObject.h"

struct Change
{
    std::string before, after;
    std::unique_ptr<GraphicsObject> *obj;
    Change(std::string before, std::string after,std::unique_ptr<GraphicsObject> *obj);
};

class ChangesStack
{
public:
    ChangesStack();
    void clearStacks();
    void addChange(std::string before, std::string after,  std::unique_ptr<GraphicsObject> * obj);
    std::tuple<std::unique_ptr<GraphicsObject>*, std::string, std::string> undo();
    std::tuple<std::unique_ptr<GraphicsObject>*, std::string, std::string> redo();

private:
    std::stack<Change> undoStack, redoStack;
};

#endif