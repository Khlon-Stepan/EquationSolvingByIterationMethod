#ifndef INTEGFUNCTION_H
#define INTEGFUNCTION_H

#include <iostream>
#include <functional>

class IntegFunction
{
public:

    IntegFunction(std::function<double(double)>& f, std::function<double(double, double)>& g, double ag, double bg);
    std::function<double(double)> h;

private:
    double x;
    double ag, bg;
    std::function<double(double)> f;
    std::function<double(double, double)> g;
    std::function<double(double)> g2;

    void setX(double x);
    void setF(std::function<double(double)>& f);
    void setG(std::function<double(double, double)>& g);
    void setIntegBorders(double a, double b);
    double integ(std::function<double(double)>& f, double a, double b);
    double stepInteg(std::function<double(double)>& f, double a, double b, double step);
};

#endif // INTEGFUNCTION_H
