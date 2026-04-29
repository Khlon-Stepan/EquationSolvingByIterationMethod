#include "graphwidget.h"
#include <algorithm>
#include <functional>
#include <cmath>

GraphWidget::GraphWidget(QWidget *parent, std::function<double(double)>& f, int xl, int yl, int xr, int yr, double a, double b)
    : QWidget(parent), Scale(xl, yl, xr, yr, a, b)
{
    setAutoFillBackground(true);
    QPalette pal = palette();
    pal.setColor(QPalette::Window, Qt::white);
    setPalette(pal);

    setF(f);
    update();
}

void GraphWidget::setF(std::function<double(double)>& f) {
    this->f = f;
}

void GraphWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), Qt::white);

    double min_value = f(b);
    double max_value = f(b);
    for (int current_px = xl; current_px <= xr; ++current_px) {
        min_value = std::min(min_value, f(getX(current_px)));
        max_value = std::max(max_value, f(getX(current_px)));
    }
    setMinMaxValue(min_value, max_value);

    int shift = 50;
    paintGreed(this, painter);

    painter.setPen(QPen(Qt::blue, 3));

    int last_py = getPy(f(getX(xl)));
    for (int current_px = xl + 1; current_px <= xr; ++current_px) {
        int current_py = getPy(f(getX(current_px)));

        paintShift(painter, current_px - 1, last_py, current_px, current_py, shift);

        last_py = current_py;
    }
}
