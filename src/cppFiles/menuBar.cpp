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

#include "menuBar.h"

MenuBar::MenuBar(QWidget *parent) : QWidget(parent)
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
    layout->addStretch();
    this->setStyleSheet("background-color: #898989; border-bottom: 1px solid black;");
}

QPushButton *MenuBar::getCloseButton() const { return closeButton; }
QPushButton *MenuBar::getOpenButton() const { return openButton; }
QPushButton *MenuBar::getSaveButton() const { return saveButton; }
QPushButton *MenuBar::getSaveAsButton() const { return saveAsButton; }
QPushButton *MenuBar::getNewButton() const { return newButton; }
QPushButton *MenuBar::getUndoButton() const { return undoButton; }
QPushButton *MenuBar::getRedoButton() const { return redoButton; }
QPushButton *MenuBar::getCutButton() const { return cutButton; }
QPushButton *MenuBar::getCopyButton() const { return copyButton; }
QPushButton *MenuBar::getPasteButton() const { return pasteButton; }

