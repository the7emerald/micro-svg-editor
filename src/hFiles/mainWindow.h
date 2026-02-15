#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QShortcut>
#include <QMainWindow>

class DrawingArea;
class MenuBar;
class ToolBar;

enum class CurrentFileState
{
    None,
    New,
    Opened
};

class MainWindow : public QMainWindow
{
protected:
    std::string openFilePath = "";
    CurrentFileState currentFileState = CurrentFileState::None;
    DrawingArea *drawingArea;
    MenuBar *menuBar;
    ToolBar *toolBar;
    QShortcut *saveShortcut = new QShortcut(QKeySequence("Ctrl+S"), this);
    QShortcut *closeShortcut = new QShortcut(QKeySequence("Ctrl+W"), this);
    QShortcut *newShortcut = new QShortcut(QKeySequence("Ctrl+N"), this);
    QShortcut *saveAsShortcut = new QShortcut(QKeySequence("Ctrl+Shift+S"), this);
    QShortcut *openShortcut = new QShortcut(QKeySequence("Ctrl+O"), this);
    QShortcut *deselectShortcut = new QShortcut(QKeySequence("Esc"), this);
    QShortcut *undoShortcut = new QShortcut(QKeySequence("Ctrl+Z"), this);
    QShortcut *redoShortcut = new QShortcut(QKeySequence("Ctrl+Y"), this);
    QShortcut *cutShortcut = new QShortcut(QKeySequence("Ctrl+X"), this);
    QShortcut *copyShortcut = new QShortcut(QKeySequence("Ctrl+C"), this);
    QShortcut *pasteShortcut = new QShortcut(QKeySequence("Ctrl+V"), this);

public:
    MainWindow(QWidget *parent);
    ~MainWindow() = default;

private:
    void saveXMlToSVGFile(std::string xml, std::string filePath);

private slots:
    void openFile();
    void closeFile();
    void saveFile();
    void saveFileAs();
    void newFile();
public slots:
    void toggleShapeEditTools(bool toggle);
};

#endif