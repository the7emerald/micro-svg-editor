#include <iostream>
#include <QColor>
#include <QPainter>
#include <QWidget>
#include <QApplication>
#include "parser.cpp"
#include <QDebug>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QMainWindow>
#include <QGridLayout>
#include <QFileDialog>

typedef long double ld;

class DrawingArea : public QWidget // create a ovverided widget
{
private:
    std::pair<ld, ld> size;

public:
    std::vector<std::unique_ptr<GraphicsObject>> objects; // contains all the circle objects
    DrawingArea(std::string file)
    {
        updateFilePath(file);
    }

    void updateFilePath(std::string file)
    {
        objects.clear();
        if (file.empty())
        {
            this->hide();
            return;
        }
        objects = readSvgXml(file, size);            // get the circle objects
        this->setFixedSize(size.first, size.second); // give the drawing area some size
        this->show();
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
protected:
    QPushButton *newButton = new QPushButton("New");
    QPushButton *openButton = new QPushButton("Open");
    QPushButton *saveButton = new QPushButton("Save");
    QPushButton *saveAsButton = new QPushButton("Save As");
    QPushButton *closeButton = new QPushButton("Close");
    QPushButton *cutButton = new QPushButton("Cut");
    QPushButton *copyButton = new QPushButton("Copy");
    QPushButton *pasteButton = new QPushButton("Paste");
    QPushButton *undoButton = new QPushButton("Undo");
    QPushButton *redoButton = new QPushButton("Redo");
    DrawingArea *window;

private slots:
    void openFile()
    {
        PRINT("hehe opening");
        QString filePath = QFileDialog::getOpenFileName(this, tr("Open File"), "./", tr("SVG (*.svg)"));
        if (filePath.isEmpty())
            return;
        std::cout << "opening: " << filePath.toStdString();
        window->updateFilePath(filePath.toStdString());
    }
    void closeFile()
    {
        PRINT("hehe closing");
        window->updateFilePath("");
    }

public:
    MenuBar(QWidget *parent = nullptr, DrawingArea *window = nullptr) : QWidget(parent)
    {
        auto *layout = new QHBoxLayout(this);
        layout->addWidget(newButton);
        layout->addWidget(openButton);
        layout->addWidget(saveButton);
        layout->addWidget(saveAsButton);
        layout->addWidget(closeButton);
        layout->addWidget(cutButton);
        layout->addWidget(copyButton);
        layout->addWidget(pasteButton);
        layout->addWidget(undoButton);
        layout->addWidget(redoButton);
        this->window = window;

        layout->addStretch();
        this->setStyleSheet("background-color: #898989; border-bottom: 1px solid black;");

        connect(openButton, &QPushButton::clicked, this, &MenuBar::openFile);
        connect(closeButton, &QPushButton::clicked, this, &MenuBar::closeFile);
    }
};

class MainWindow : public QMainWindow
{
protected:
    std::string file = "";

public:
    MainWindow(QWidget *parent)
        : QMainWindow(parent)
    {
        QWidget *central = new QWidget(this);
        setCentralWidget(central);
        central->setStyleSheet("background-color: #2d2d2d;"); // bg color

        auto *mainLayout = new QGridLayout(central);
        auto *toolBar = new ToolBar();
        auto *canvas = new DrawingArea(file);
        auto *menuBar = new MenuBar(nullptr, canvas);

        mainLayout->addWidget(menuBar, 0, 1);
        mainLayout->addWidget(canvas, 1, 1, Qt::AlignCenter);
        mainLayout->addWidget(toolBar, 1, 0);
    }

    // void updateFilePath(std::string file)
    // {
    //     this->file = file;
    //     auto *canvas = findChild<DrawingArea *>();
    //     if (canvas)
    //     {
    //         canvas->updateFilePath(file);
    //     }
    // }
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv); // create a qt application which will hold everything -- kind of the main window

    MainWindow w(nullptr);
    w.showMaximized();

    return app.exec();
}