#ifndef INTEGWIDGET_H
#define INTEGWIDGET_H

#include <QMainWindow>
#include <QWidget>
#include <QPainter>
#include <QMessageBox>
#include <functional>

#include "integfunction.h"
#include "scale.h"
#include "greed.h"

class IntegWidget : public QWidget, public IntegFunction, public Scale, public Greed
{
    Q_OBJECT
public:
    void setEps(double eps);
    void setF(std::function<double(double)>& f);
    void setX0(double x0);
    void setEqFlag(bool eq_flag);
    void setEqFlag2(bool eq_flag2);
    void setSolveEq(bool solve_eq);
    bool getSolveEq();
    IntegWidget(QWidget *parent, std::function<double(double)>& f, std::function<double(double, double)>& g, int xl, int yl, int xr, int yr, double a, double b, double ag, double bg, bool solve_eq);

private:
    bool solve_eq = true;
    double x0 = 0.0;
    bool eq_flag = false;
    bool eq_flag2 = false;
    double eps = 0.1;

protected:
    std::function<double(double)> f;
    void paintFunction(QPainter& painter, std::function<double(double)>& f);
    void paintEvent(QPaintEvent *event) override;
};

#endif // INTEGWIDGET_H
