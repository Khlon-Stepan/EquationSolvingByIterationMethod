#ifndef SCALE_H
#define SCALE_H

class Scale {
public:
    Scale(int xl, int yl, int xr, int yr, double a, double b);
    void setBorders(double a, double b);
    void setFrame(int xl, int yl, int xr, int yr);
    void setMinMaxValue(double min_value, double max_value);
    int getPy(double y);
    int getPx(double x);
    double getX(int px);
    int xl, yl, xr, yr;
    double min_value, max_value;
    double a, b;
};

#endif // SCALE_H
