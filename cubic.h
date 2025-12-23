#ifndef CUBIC_H
#define CUBIC_H

class Cubic {
public:
    double x1, x2, x3, x4;

    Cubic(double a, double b, double c, double d);
    bool norm(double &A, double &B, double &C);
};

#endif // CUBIC_H
