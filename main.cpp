#include <iostream>
#include <QColor>
#include <QPainter>
#include <QWidget>
#include <QApplication>
#include "parser.cpp"
#include <QDebug>
#include <QVBoxLayout>
#include <QPushButton>
#include <QMainWindow>

typedef long double ld;
std::string file = "try.svg";

class DrawingArea : public QWidget // create a ovverided widget
{
private:
    std::pair<ld, ld> size;

public:
    std::vector<std::unique_ptr<GraphicsObject>> objects; // contains all the circle objects
    DrawingArea(std::string file)
    {
        objects = readSvgXml(file, size);            // get the circle objects
        this->setFixedSize(size.first, size.second); // give the drawing area some size
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);                        // initalize the painter
        painter.setRenderHint(QPainter::Antialiasing); // antialiasing leads to smoother curves

        for (auto &obj : objects)
        {
            obj->draw(painter);
        }
    }
};

class ToolBar : public QWidget
{
public:
    ToolBar(QWidget *parent = nullptr) : QWidget(parent)
    {
        auto *layout = new QVBoxLayout(this);
        layout->addWidget(new QPushButton("Rectangle"));
        layout->addWidget(new QPushButton("Circle"));
        layout->addStretch();
        this->setStyleSheet("background-color: #898989; border-right: 1px solid black;");
    }
};

class MenuBar : public QWidget
{
public:
    MenuBar(QWidget *parent = nullptr) : QWidget(parent)
    {
        auto *layout = new QHBoxLayout(this);
        layout->addWidget(new QPushButton("New"));
        layout->addWidget(new QPushButton("Open"));
        layout->addWidget(new QPushButton("Save"));
        layout->addWidget(new QPushButton("Save As"));
        layout->addWidget(new QPushButton("Close"));
        layout->addWidget(new QPushButton("Cut"));
        layout->addWidget(new QPushButton("Copy"));
        layout->addWidget(new QPushButton("Paste"));
        layout->addWidget(new QPushButton("Undo"));
        layout->addWidget(new QPushButton("Redo"));

        layout->addStretch();
        this->setStyleSheet("background-color: #898989; border-bottom: 1px solid black;");
    }
};

class MainWindow : public QMainWindow
{
public:
    MainWindow(QWidget *parent, std::string file)
        : QMainWindow(parent)
    {
        QWidget *central = new QWidget(this);
        setCentralWidget(central);
        central->setStyleSheet("background-color: #2d2d2d;"); //bg color

        auto *mainLayout = new QGridLayout(central);
        auto *toolBar = new ToolBar();
        auto *canvas = new DrawingArea(file);
        auto *menuBar = new MenuBar();

        mainLayout->addWidget(menuBar, 0, 1);
        mainLayout->addWidget(canvas, 1, 1, Qt::AlignCenter);
        mainLayout->addWidget(toolBar, 1, 0);
    }
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv); // create a qt application which will hold everything -- kind of the main window

    MainWindow w(nullptr, file);
    w.showMaximized();

    return app.exec();
}