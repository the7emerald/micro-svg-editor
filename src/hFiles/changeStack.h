#ifndef CHANGESSTACK_H
#define CHANGESSTACK_H

#include <stack>
#include <string>

enum class ChangeType
{
    Create,
    Delete,
    Edit
};

struct Change
{
    std::string before, after;
    int index;
    Change(std::string before, std::string after,int index);
};

class ChangesStack
{
public:
    ChangesStack();
    void clearStacks();
    void addChange(std::string before, std::string after,  int index);
    std::tuple<int, std::string, std::string> undo();
    std::tuple<int, std::string, std::string> redo();

private:
    std::stack<Change> undoStack, redoStack;
};

#endif