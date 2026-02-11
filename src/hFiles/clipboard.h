#ifndef CLIPBOARD_H
#define CLIPBOARD_H

#include <string>

enum ClipType{
    CUT,
    COPY,
    NONE
};

class ClipBoard
{
    private:
    ClipType type=ClipType::NONE;
    std::string xml="";

    public:
    ClipBoard();
    void cutClip(std::string xml);
    void copyClip(std::string xml);
    std::string pasteClip();
    void clearClip();
};

#endif