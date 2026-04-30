#include "mainwindow.h"
#include "config.h"
#include "integwidget.h"
#include "inputborders.h"
#include "inputeps.h"
#include "showlinebutton.h"

#include <cmath>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    central->setMinimumSize(SCREEN_WIDTH, SCREEN_HEIGHT);
    QHBoxLayout *mainLayout = new QHBoxLayout(central);
    QVBoxLayout *nmainLayout = new QVBoxLayout(central);

    int xl = 0;
    int yl = 0;
    int xr = 1000;
    int yr = 800;
    double a = -0.400000;
    double b = 2.100;
    std::function<double(double)> myF = [](double x) { return x - 0.5 / 30.0; };
    double ag = -10;
    double bg = 1;
    double eps = 1e-4;
    std::function<double(double, double)> myG = [](double x, double y) { return exp(y * x); };
    bool solve_eq = true;

    IntegWidget* graphArea = new IntegWidget(this, myF, myG, xl, yl, xr, yr, a, b, ag, bg, solve_eq);
    ShowLineButton* showButton = new ShowLineButton(this, graphArea);
    nmainLayout->addWidget(showButton);
    NumberInputWidget* input_borders = new NumberInputWidget(this, graphArea);
    if (solve_eq) {
        EpsInputWidget* input_eps = new EpsInputWidget(this, graphArea);
        nmainLayout->addWidget(input_eps);
    }
    nmainLayout->addWidget(input_borders);
    mainLayout->addWidget(graphArea);
    mainLayout->addLayout(nmainLayout);
}

MainWindow::~MainWindow()
{

}