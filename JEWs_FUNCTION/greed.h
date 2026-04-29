#ifndef GREED_H
#define GREED_H

#include "scale.h"
#include <string>
#include <QMainWindow>
#include <QWidget>
#include <QPainter>
#include <QRegularExpression>

class Greed
{
protected:
    bool checkStartAndStep(double a, double b, double start, double step);
    std::string cleanNumber(long long val, int deg);
    std::pair<double, double> startAndStep(double a, double b);
    void paintShift(QPainter& painter, int x1, int y1, int x2, int y2, int shift);
    void paintGreed(Scale* scale, QPainter& painter);
};

#endif // GREED_H
