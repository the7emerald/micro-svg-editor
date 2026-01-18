#include <QApplication>
#include <QWidget>
#include <QPainter>
#include <QSvgRenderer>

class SvgWidget : public QWidget {
    QSvgRenderer renderer;

public:
    SvgWidget() : renderer(QStringLiteral("circle.svg")) {}

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        QRect targetRect(10, 10, width() - 20, height() - 20);
        renderer.render(&painter, targetRect);
    }
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    SvgWidget window;
    window.resize(400, 400);
    window.setWindowTitle("Qt SVG Red Circle");
    window.show();

    return app.exec();
}
