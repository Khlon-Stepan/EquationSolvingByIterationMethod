#include "integfunction.h"

void IntegFunction::setX(double x) {
    this->x = x;
}

IntegFunction::IntegFunction(std::function<double(double)>& f, std::function<double(double, double)>& g, double ag, double bg) {
    setF(f);
    setG(g);
    setIntegBorders(ag, bg);
    this->g2 = [this](double x) -> double {
        return this->g(this->x, x);
    };
    this->h = [this](double x) -> double {
        this->setX(x);
        return this->f(x) + x * (2 - x) * this->integ(this->g2, this->ag, this->bg) / 30.0;
    };
}

void IntegFunction::setG(std::function<double(double, double)>& g) {
    this->g = g;
}

void IntegFunction::setF(std::function<double(double)>& f) {
    this->f = f;
}

void IntegFunction::setIntegBorders(double ag, double bg) {
    this->ag = ag;
    this->bg = bg;
}

double IntegFunction::stepInteg(std::function<double(double)>& f, double a, double b, double step) {
    double res = 0.0;
    double ceps = 1e-5;
    for (double left_pos = a; left_pos + step < b - ceps; left_pos += step) {
        double x0 = left_pos;
        double y0 = f(x0);
        double x2 = left_pos + step;
        double y2 = f(x2);
        double x1 = (x0 + x2) / 2.0;
        double y1 = f(x1);
        res += (x2 - x0) / 6 * (y0 + 4*y1 + y2);
    }
    return res;
}

double IntegFunction::integ(std::function<double(double)>& f, double a, double b) {
    double step = (b - a) / 10000.0;
    double new_res = stepInteg(f, a, b, step);
    return new_res;
}
