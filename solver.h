#ifndef SOLVER_H
#define SOLVER_H
#include "complex.h"
#include "cubic.h"

class Solver {
    double myCbrt(double v);
    double disc(double p, double q);

    void solve1(double p, double q, Complex r[3]);
    void solve2(double q, Complex r[3]);
    void solve3(double p, double q, Complex r[3]);

    void solveLow(double p, double q, Complex r[3]);

public:
    bool solve(Cubic &eq, Complex r[3]);
    int run();
};

#endif // SOLVER_H
