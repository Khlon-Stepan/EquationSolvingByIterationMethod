#ifndef GRAPHWIDGET_H
#define GRAPHWIDGET_H

#include "scale.h"
#include "greed.h"

#include <QMainWindow>
#include <QWidget>
#include <QPainter>
#include <functional>

class GraphWidget : public QWidget, public Scale, public Greed
{
    Q_OBJECT
public:
    std::function<double(double)> f;
    void setF(std::function<double(double)>& f);
    GraphWidget(QWidget *parent, std::function<double(double)>& f, int xl, int yl, int xr, int yr, double a, double b);

protected:
    void paintEvent(QPaintEvent *event) override;
};

#endif // GRAPHWIDGET_H
