#ifndef CLIPBOARD_H
#define CLIPBOARD_H

#include <string>

enum class ShapeType;
enum class ClipType
{
    CUT,
    COPY,
    NONE
};

class ClipBoard
{
private:
    ClipType type = ClipType::NONE;
    std::string xml = "";
    ShapeType shapeType;

public:
    ClipBoard();
    void cutClip(std::string xml, ShapeType shapeType);
    void copyClip(std::string xml, ShapeType shapeType);
    std::pair<std::string,ShapeType> pasteClip();
    void clearClip();
};

#endif