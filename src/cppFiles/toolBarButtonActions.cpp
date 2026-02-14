#include "toolBar.h"

#include <QColor>
#include <QColorDialog>
#include <QInputDialog>

#include "drawingArea.h"

//open a numerical input dialog to take in input
ld ToolBar::openNumInputDialog(std::string title, std::string labelText, ld defaultValue, ld minVal, ld maxVal)
{
    bool validInput;
    ld num = QInputDialog::getDouble(this, title.c_str(), labelText.c_str(), defaultValue, minVal, maxVal, 2, &validInput);
    if (validInput)
        return num;
    else
        return defaultValue;
}

//open a string input dialog to take in input
std::string ToolBar::openStrInputDialog(std::string title, std::string labelText, std::string defaultValue)
{
    bool validInput;
    QString str = QInputDialog::getText(this, title.c_str(), labelText.c_str(), QLineEdit::Normal, defaultValue.c_str(), &validInput);
    if (validInput)
        return str.toStdString();
    else
        return defaultValue;
}

// change shape properties by calling functions on drawing area
void ToolBar::fillBtnClicked()
{
    if (!isValidSelection())
        return;
    QColor color = QColorDialog::getColor(QColor(drawingArea->getSelectedFill().c_str()), this, "Select Fill Color");
    if (color.isValid())
        drawingArea->updateFill(color.name().toStdString());
}

void ToolBar::strokeBtnClicked()
{
    if (!isValidSelection())
        return;
    QColor color = QColorDialog::getColor(QColor(drawingArea->getSelectedStroke().c_str()), this, "Select Stroke Color");
    if (color.isValid())
        drawingArea->updateStroke(color.name().toStdString());
}

void ToolBar::editTextBtnClicked()
{
    if (!isValidSelection())
        return;
    std::string currText = drawingArea->getSelectedText();
    std::string newText = openStrInputDialog("Edit Text", "Enter new text:", currText);
    drawingArea->updateText(newText);
}

// a general helper function to avoid rewriting the same code again and again for all numerical shape edits
void ToolBar::updateNumDialogProprty(std::function<ld()> getCurrValue, std::function<void(ld)> updateFunc, std::string title, std::string labelText)
{
    if (!isValidSelection())
        return;
    ld currValue = getCurrValue();
    ld newValue = openNumInputDialog(title, labelText, currValue, 0.1, 1000.0);
    updateFunc(newValue);
}