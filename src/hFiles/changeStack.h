#ifndef CHANGESSTACK_H
#define CHANGESSTACK_H

#include <stack>
#include <string>

enum class ShapeType;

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
    ShapeType shapeType;
    Change(std::string before, std::string after, int index, ChangeType type, ShapeType shapeType);
};

class ChangesStack
{
public:
    ChangesStack();
    void clearStacks();
    void addChange(std::string before, std::string after, int index, ChangeType type, ShapeType shapeType);
    std::tuple<int, std::string, ChangeType, ShapeType> undo(); // index, goTo, change type, shape type
    std::tuple<int, std::string, ChangeType, ShapeType> redo();

private:
    std::stack<Change> undoStack, redoStack;
};

#endif