#include "scale.h"
#include <QWidget>

Scale::Scale(int xl, int yl, int xr, int yr, double a, double b) {
    this->setFrame(xl, yl, xr, yr);
    this->setBorders(a, b);
}

void Scale::setBorders(double a, double b) {
    if (a > b) {
        qDebug() << "Function borders error";
        return;
    }
    this->a = a;
    this->b = b;
}

void Scale::setFrame(int xl, int yl, int xr, int yr) {
    if (xl >= xr || yl >= yr) {
        qDebug() << "Frame coordinates error";
        return;
    }
    this->xl = xl;
    this->yl = yl;
    this->xr = xr;
    this->yr = yr;
}

double Scale::getX(int px) {
    return this->a + (px - this->xl) * (this->b - this->a) / (this->xr - this->xl);
}

int Scale::getPx(double x) {
    return this->xl + (int)((this->xr - this->xl) * (x - this->a) / (this->b - this->a));
}

int Scale::getPy(double y) {
    return this->yr - (int)((y - this->min_value) * (this->yr - this->yl) / (this->max_value - this->min_value));
}

void Scale::setMinMaxValue(double min_value, double max_value) {
    this->min_value = min_value;
    this->max_value = max_value;
}
