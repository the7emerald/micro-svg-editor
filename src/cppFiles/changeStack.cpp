#include "changeStack.h"
#include <iostream>
Change::Change(std::string before, std::string after, int index)
{
    this->before = before;
    this->after = after;
    this->index= index;
}
ChangesStack::ChangesStack() {}
void ChangesStack::addChange(std::string before, std::string after,  int index)
{
    if(before == after)
        return;
    std::cout<<"aded change"<<std::endl;
    std::cout<<"from "<<before<<" to "<<after<<std::endl;
    undoStack.push(Change(before,after,index));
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

std::tuple<int, std::string, std::string> ChangesStack::undo()
{
    if (undoStack.empty())
        return {-1,"",""};
    std::cout<<"undo change"<<std::endl;
    std::cout<<"undoing from "<<undoStack.top().before<<" to "<<undoStack.top().after<<std::endl;
    Change change = undoStack.top();
    undoStack.pop();
    redoStack.push(change);
    return {change.index, change.before,change.after};
}

std::tuple<int, std::string, std::string> ChangesStack::redo()
{
    if (redoStack.empty())
        return {-1,"",""};
    std::cout<<"redo change"<<std::endl;
    std::cout<<"redoing from "<<redoStack.top().before<<" to "<<redoStack.top().after<<std::endl;
    Change change = redoStack.top();
    redoStack.pop();
    undoStack.push(change);
    return {change.index, change.after,change.before};
}