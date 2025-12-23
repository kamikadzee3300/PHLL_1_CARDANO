#include "cubic.h"
#include <cmath>

Cubic::Cubic(double a, double b, double c, double d) {
    x1 = a;
    x2 = b;
    x3 = c;
    x4 = d;
}

bool Cubic::norm(double &A, double &B, double &C) {
    double eps = 1e-12;

    if (std::fabs(x1) < eps)
        return false;

    A = x2 / x1;
    B = x3 / x1;
    C = x4 / x1;

    return true;
}
