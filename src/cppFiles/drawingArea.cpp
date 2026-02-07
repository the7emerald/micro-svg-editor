#include <iostream>
#include <QColor>
#include <QPainter>
#include <QWidget>
#include <QApplication>
#include <QDebug>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QMainWindow>
#include <QGridLayout>
#include <QFileDialog>

#include "graphicsObject.h"
#include "drawingArea.h"
#include "parser.h"

DrawingArea::DrawingArea(std::string file)
{
    updateFilePath(file);
}

void DrawingArea::updateFilePath(std::string file)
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

void DrawingArea::paintEvent(QPaintEvent *)
{
    QPainter painter(this);                        // initalize the painter
    painter.setRenderHint(QPainter::Antialiasing); // antialiasing leads to smoother curves

    for (auto &obj : objects)
    {
        obj->draw(painter);
    }
}