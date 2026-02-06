#include <iostream>
#include <QColor>
#include <QPainter>
#include <QWidget>
#include <QApplication>
#include "parser.cpp"
#include <QDebug>

typedef long double ld;

class DrawingArea : public QWidget // create a ovverided widget
{
private:
    std::pair<ld, ld> size;

public:
    std::vector<std::unique_ptr<GraphicsObject>> objects; // contains all the circle objects
    DrawingArea(std::string file)
    {
        objects = readSvgXml(file, size);      // get the circle objects
        this->resize(size.first, size.second); // give the drawing area some size
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);                        // initalize the painter
        painter.setRenderHint(QPainter::Antialiasing); // antialiasing leads to smoother curves

        for (auto &obj : objects)
        {
            obj->draw(painter);
            // drawCircle(painter, obj); //draw all the circles
        }
    }
};

std::string file = "try.svg";
int main(int argc, char *argv[])
{
    QApplication app(argc, argv); // create a qt application which will hold everything -- kind of the main window

    DrawingArea drawingArea(file);
    drawingArea.show(); // show the drawing area
    return app.exec();
}