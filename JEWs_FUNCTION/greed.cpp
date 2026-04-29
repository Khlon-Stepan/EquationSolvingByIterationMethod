#include "greed.h"

bool Greed::checkStartAndStep(double a, double b, double start, double step) {
    if (start < a || b < start) {
        return false;
    }
    int cnt = 1;
    while (cnt < 20 && start + step < b) {
        start += step;
        cnt++;
    }
    return (7 <= cnt && cnt <= 17);
}

std::string Greed::cleanNumber(long long val, int deg) {
    std::string res = "";
    std::string sval = std::to_string(val);
    if (val < 0) {
        for (int i = sval.size() - 1; i >= 1; --i) {
            if (deg == 0) {
                res += ".";
            }
            res += sval[i];
            deg--;
        }
        if (deg >= 0) {
            while (deg > 0) {
                deg--;
                res += "0";
            }
            res += ".0";
        }
        res += "-";
        reverse(res.begin(), res.end());
    } else {
        for (int i = sval.size() - 1; i >= 0; --i) {
            if (deg == 0) {
                res += ".";
            }
            res += sval[i];
            deg--;
        }
        if (deg >= 0) {
            while (deg > 0) {
                deg--;
                res += "0";
            }
            res += ".0";
        }
        reverse(res.begin(), res.end());
    }
    while (res.back() == '0') {
        res.pop_back();
    }
    if (res.back() == '.') {
        res.pop_back();
    }
    return res;
}

std::pair<double, double> Greed::startAndStep(double a, double b) {
    int deg = 0;
    double deg2 = 1.0;
    while (floor(b) - ceil(a) < 9) {
        deg++;
        deg2 *= 10.0;
        a *= 10.0;
        b *= 10.0;
    }
    long long fb = floor(b);
    long long ca = ceil(a);
    for (int i = 19; i >= 9; --i) {
        long long step = ((fb - ca) + std::min(fb - ca, (long long) i) - 1) / std::min(fb - ca,(long long) i);
        long long start = ca;
        if (i != 9 && !checkStartAndStep(a, b, start, step)) {
            start = ca - 1 + step;
            if (i != 9 && !checkStartAndStep(a, b, start, step)) {
                continue;
            }
        }

        double startd = start / deg2;
        double stepd = step / deg2;
        return {startd, stepd};
    }
    return {-1, -1};
}

void Greed::paintShift(QPainter& painter, int x1, int y1, int x2, int y2, int shift) {
    painter.drawLine(x1 + shift, y1 + shift, x2 + shift, y2 + shift);
}

void Greed::paintGreed(Scale* scale, QPainter& painter) {
    int shift = 50;

    // сеточка
    QPen dashPen;
    dashPen.setColor(QColor(49, 51, 53, 255));
    dashPen.setWidth(2);
    painter.setPen(dashPen);

    // Oy
    if (scale->a <= 0 && 0 <= scale->b) {
        int ppos = scale->getPx(0.0);
        paintShift(painter, ppos, scale->yr + 10, ppos, scale->yl - 20, 50);
        paintShift(painter, ppos - std::tan(M_PI / 7) * 7, scale->yl - 10 + 7, ppos, scale->yl - 20, 50);
        paintShift(painter, ppos + std::tan(M_PI / 7) * 7, scale->yl - 10 + 7, ppos, scale->yl - 20, 50);
    }
    // Ox
    if (scale->min_value <= 0 && 0 <= scale->max_value) {
        int ppos = scale->getPy(0.0);
        paintShift(painter, scale->xl - 10, ppos, scale->xr + 20, ppos, 50);
        paintShift(painter, scale->xr + 10 - 7, ppos - std::tan(M_PI / 7) * 7, scale->xr + 20, ppos, 50);
        paintShift(painter, scale->xr + 10 - 7, ppos + std::tan(M_PI / 7) * 7, scale->xr + 20, ppos, 50);
    }

    dashPen.setColor(QColor(72, 72, 72, 70));
    dashPen.setWidth(1);
    dashPen.setStyle(Qt::DashLine);
    painter.setPen(dashPen);
    std::pair<double, double> start_and_step = startAndStep(scale->a, scale->b);
    for (double pos = start_and_step.first; pos < scale->b; pos += start_and_step.second) {
        int ppos = scale->getPx(pos);
        paintShift(painter, ppos, scale->xl, ppos, scale->yr + 5, shift);
    }
    start_and_step = startAndStep(scale->min_value, scale->max_value);
    for (double pos = start_and_step.first; pos < scale->max_value; pos += start_and_step.second) {
        int ppos = scale->getPy(pos);
        paintShift(painter, scale->xl - 5, ppos, scale->xr, ppos, shift);
    }

    QFont labelFont("Arial", 8);
    painter.setFont(labelFont);
    painter.setPen(QColor(0, 0, 0, 180));
    start_and_step = startAndStep(scale->a, scale->b);
    for (double pos = start_and_step.first; pos < scale->b; pos += start_and_step.second) {
        int ppos = scale->getPx(pos);
        if (ppos >= scale->xl && ppos <= scale->xr) {
            QString label;
            if (pos == int(pos)) {
                label = QString::number(int(pos));
            } else {
                label = QString::number(pos, 'f', 7);
                label.remove(QRegularExpression("\\.?0+$"));
            }

            painter.drawText(ppos - 20 + shift, scale->yr + 10 + shift, 40, 20, Qt::AlignCenter, label);
        }
    }

    start_and_step = startAndStep(scale->min_value, scale->max_value);
    for (double pos = start_and_step.first; pos < scale->max_value; pos += start_and_step.second) {
        int ppos = scale->getPy(pos);
        if (ppos >= scale->yl && ppos <= scale->yr) {
            QString label;
            if (pos == int(pos)) {
                label = QString::number(int(pos));
            } else {
                label = QString::number(pos, 'f', 7);
                label.remove(QRegularExpression("\\.?0+$"));
            }

            painter.drawText(scale->xl - 55 + shift, ppos - 10 + shift, 40, 20, Qt::AlignRight | Qt::AlignVCenter, label);
        }
    }
}
