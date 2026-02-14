#include "task1.h"
#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

double calculateM(double x1, double y1, double x2, double y2) {
    return (y2 - y1) / (x2 - x1);
}

double calculateB(double x, double y, double m) {
    return y - m * x;
}

double line(double x, double m, double b) {
    return m * x + b;
}

double logarithm(double x) {
    double arg = 2 + x;
    if (arg <= 0) return -INFINITY;
    return log2(arg);
}

double circle(double x, double h, double k, double r) {
    double part = r * r - (x - h) * (x - h);
    if (part < 0) return -INFINITY;
    return k + sqrt(part);
}

void runTask1() {
    double xStart = -7.0, xEnd = 5.0, dx = 0.5;
    cout << "  X\t f(X)" << endl;
    cout << "--------------" << endl;

    double x1 = -7.0, y1 = 0.0;
    double x2 = -6.0, y2 = -2.0;
    double m = calculateM(x1, y1, x2, y2);
    double b = calculateB(x1, y1, m);

    double h1 = -4.0, k1 = -2.0, r1 = 2.0;
    double h2 = 3.0, k2 = 0.0, r2 = 1.0;

    for (double x = xStart; x <= xEnd; x += dx) {
        double y;
        
        if (x >= -7.0 && x <= -6.0) y = line(x, m, b);
        else if (x > -6.0 && x <= -2.0) y = circle(x, h1, k1, r1);
        else if (x > -2.0 && x <= 2.0) y = logarithm(x);
        else if (x > 2.0 && x <= 4.0) y = circle(x, h2, k2, r2);
        else if (x >= 4.0 && x <= 5.0) y = 0.0;
        else y = -INFINITY;

        if (y == -INFINITY || isnan(y))
            cout << fixed << setprecision(2) << x << "\t -inf" << endl;
        else
            cout << fixed << setprecision(2) << x << "\t " << setprecision(4) << y << endl;
    }
}