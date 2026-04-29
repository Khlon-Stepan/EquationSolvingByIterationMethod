#include "integwidget.h"
#include <algorithm>
#include <cmath>
#include <functional>

IntegWidget::IntegWidget(QWidget *parent, std::function<double(double)>& f, std::function<double(double, double)>& g, int xl, int yl, int xr, int yr, double a, double b, double ag, double bg, bool solve_eq)
    : QWidget(parent), IntegFunction(f, g, ag, bg), Scale(xl, yl, xr, yr, a, b)
{
    setAutoFillBackground(true);
    QPalette pal = palette();
    pal.setColor(QPalette::Window, Qt::white);
    setPalette(pal);
    setSolveEq(solve_eq);
    setF(f);
    update();
}

void IntegWidget::setSolveEq(bool solve_eq) {
    this->solve_eq = solve_eq;
}

void IntegWidget::setX0(double x0) {
    this->x0 = x0;
}
void IntegWidget::setEqFlag(bool eq_flag) {
    this->eq_flag = eq_flag;
}
void IntegWidget::setEqFlag2(bool eq_flag2) {
    this->eq_flag2 = eq_flag2;
}

void IntegWidget::setF(std::function<double(double)>& f) {
    this->f = f;
    update();
}

void IntegWidget::setEps(double eps) {
    this->eps = eps;
}

void IntegWidget::paintFunction(QPainter& painter, std::function<double(double)>& f) {
    int shift = 50;
    painter.setPen(QPen(Qt::blue, 3));
    int last_py = getPy(f(getX(xl)));
    for (int current_px = xl + 1; current_px <= xr; ++current_px) {
        int current_py = getPy(f(getX(current_px)));
        paintShift(painter, current_px - 1, last_py, current_px, current_py, shift);
        last_py = current_py;
    }
}

void IntegWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), Qt::white);

    std::function<double(double)> fx = [](double x) { return x; };
    std::function<double(double)> fmx = [](double x) { return -x; };

    double min_value = h(b);
    double max_value = h(b);
    for (int current_px = xl; current_px <= xr; ++current_px) {
        min_value = std::min(min_value, h(getX(current_px)));
        max_value = std::max(max_value, h(getX(current_px)));
    }
    if (this->solve_eq) {
        for (int current_px = xl; current_px <= xr; ++current_px) {
            min_value = std::min(min_value, fx(getX(current_px)));
            max_value = std::max(max_value, fx(getX(current_px)));
        }
    }
    setMinMaxValue(min_value, max_value);

    paintGreed(this, painter);
    paintFunction(painter, h);
    if (this->solve_eq) {
        paintFunction(painter, fx);
    }

    if (this->solve_eq) {
        if (eq_flag) {
            painter.setPen(QPen(Qt::red, 3));
            double cur_x = x0;
            for (int i = 0; i < 100; ++i) {
                int current_px = getPx(cur_x);
                int current_py = getPy(h(cur_x));
                int current_py2 = getPy(fx(cur_x));
                paintShift(painter, current_px, current_py, current_px, current_py2, 50);
                if (abs(h(cur_x) - cur_x) < eps) {
                    break;
                }
                cur_x = h(cur_x);
                int current_px2 = getPx(cur_x);
                paintShift(painter, current_px, current_py, current_px2, current_py, 50);
            }

            if (eq_flag2) {
                // QMessageBox *msgBox = new QMessageBox(this);
                // msgBox->setAttribute(Qt::WA_DeleteOnClose);
                // msgBox->setWindowTitle("Уравнение решено");
                // msgBox->setText(QString("x = %1\n").arg(cur_x, 0, 'f', 6));
                // msgBox->setStandardButtons(QMessageBox::Ok);
                // msgBox->show();
                if (abs(h(cur_x) - cur_x) < eps) {
                    QMessageBox::information(this, "Уравнение решено",
                                             QString("x = %1\ndelta = %2\n")
                                                 .arg(cur_x, 0, 'f', 15)
                                                 .arg(h(cur_x) - cur_x, 0, 'f', 15));
                } else {
                    QMessageBox::information(this, "Уравнение решено",
                                             QString("Нет решения"));
                }
            }
            eq_flag2 = false;
        }
    }
}
