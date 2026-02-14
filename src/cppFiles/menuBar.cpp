#include "menuBar.h"

#include <QWidget>
#include <QHBoxLayout>
#include <QPushButton>

MenuBar::MenuBar(QWidget *parent) : QWidget(parent)
{
    //add buttons to layout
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
    setAttribute(Qt::WA_StyledBackground, true); //set bg color using the stylesheet
    this->setStyleSheet(" background-color: #898989; border-bottom: 1px solid black; ");
    //map the buttons to signals that the main window can connect to
    connect(newButton, &QPushButton::clicked, this, &MenuBar::clickedNewButton);
    connect(openButton, &QPushButton::clicked, this, &MenuBar::clickedOpenButton);
    connect(saveButton, &QPushButton::clicked, this, &MenuBar::clickedSaveButton);
    connect(saveAsButton, &QPushButton::clicked, this, &MenuBar::clickedSaveAsButton);
    connect(closeButton, &QPushButton::clicked, this, &MenuBar::clickedCloseButton);
    connect(cutButton, &QPushButton::clicked, this, &MenuBar::clickedCutButton);
    connect(copyButton, &QPushButton::clicked, this, &MenuBar::clickedCopyButton);
    connect(pasteButton, &QPushButton::clicked, this, &MenuBar::clickedPasteButton);
    connect(undoButton, &QPushButton::clicked, this, &MenuBar::clickedUndoButton);
    connect(redoButton, &QPushButton::clicked, this, &MenuBar::clickedRedoButton);
}

