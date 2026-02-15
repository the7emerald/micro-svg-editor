#ifndef CHANGESSTACK_H
#define CHANGESSTACK_H

#include <stack>
#include <string>

enum class ChangeType
{
    Create,
    Delete,
    Edit,
    None
};

struct Change
{
    std::string before, after;
    int index;
    ChangeType type;
    Change(std::string before, std::string after,int index, ChangeType type);
};

class ChangesStack
{
public:
    ChangesStack();
    void clearStacks();
    void addChange(std::string before, std::string after,  int index, ChangeType type);
    std::tuple<int, std::string, std::string, ChangeType> undo();
    std::tuple<int, std::string, std::string, ChangeType> redo();

private:
    std::stack<Change> undoStack, redoStack;
};

#endif