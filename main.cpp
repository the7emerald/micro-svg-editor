#include <QApplication>
#include <QMainWindow>
#include <QSvgWidget>
#include <QVBoxLayout>
#include <QWidget>
#include <iostream>
#include <QSvgRenderer>
#include <QSize>
#include <QMouseEvent>

// class MainWindow : public QMainWindow
// {
// protected:
//     void mousePressEvent(QMouseEvent *event) override
//     {
//         if (event->button() == Qt::LeftButton)
//         {
//             std::cout << "Left click at: "
//                       << event->x() << ", " << event->y() << std::endl;
//         }
//     }
// };

// class ClickableSvg : public QSvgWidget
// {
// public:
//     using QSvgWidget::QSvgWidget;

// protected:
//     void mousePressEvent(QMouseEvent *event) override
//     {
//         if (event->button() == Qt::LeftButton)
//         {
//             std::cout << "SVG clicked at: "
//                       << event->x() << ", " << event->y() << std::endl;
//         }
//     }
// };

// int main(int argc, char *argv[])
// {
//     QApplication app(argc, argv);

//     // Create the main window
//     MainWindow window;
//     window.setWindowTitle("SVG Editor");
//     window.setGeometry(100, 100, 500, 500); // at (x,y) with dimensions (width, height)

//     // Create a central widget
//     QWidget *centralWidget = new QWidget(&window);
//     window.setCentralWidget(centralWidget);

//     // Create a layout
//     QVBoxLayout *layout = new QVBoxLayout(centralWidget);
//     layout->setContentsMargins(10, 10, 10, 10);

//     // Create an SVG widget and load the circle.svg file
//     ClickableSvg *svgWidget = new ClickableSvg("freeHand.svg");
//     QSize svgSize=svgWidget->renderer()->defaultSize();
//     svgWidget->setFixedSize(svgSize);

//     // Add the SVG widget to the layout
//     layout->addWidget(svgWidget);

//     // Show the window
//     window.show();

//     return app.exec();
// }

#include "parser.cpp"
std::string file="circle.svg";
int main()
{
    bool success = readSvgXml(file);
    if (!success)
    {
        std::cerr << ("Failed to open SVG file") << std::endl;
    }
    return 0;
}