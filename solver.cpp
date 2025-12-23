#include "solver.h"
#include <iostream>
#include <cmath>

double Solver::myCbrt(double v) {
    if (v >= 0)
        return std::pow(v, 1.0 / 3.0);
    else
        return -std::pow(-v, 1.0 / 3.0);
}

double Solver::disc(double p, double q) {
    return q * q / 4 + p * p * p / 27;
}

void Solver::solve1(double p, double q, Complex r[3]) {
    double d = disc(p, q);
    double s = std::sqrt(d);

    double u = myCbrt(-q / 2 + s);
    double v = myCbrt(-q / 2 - s);

    r[0] = Complex(u + v, 0);

    double rr = -(u + v) / 2;
    double ii = (std::sqrt(3.0) / 2) * (u - v);

    r[1] = Complex(rr, ii);
    r[2] = Complex(rr, -ii);
}

void Solver::solve2(double q, Complex r[3]) {
    double u = myCbrt(-q / 2);

    r[0] = Complex(2 * u, 0);
    r[1] = Complex(-u, 0);
    r[2] = Complex(-u, 0);
}

void Solver::solve3(double p, double q, Complex r[3]) {
    double pi = 3.1415926535;

    double ang = std::acos((-q / 2) / std::sqrt(-(p * p * p) / 27));
    double t = 2 * std::sqrt(-p / 3);

    r[0] = Complex(t * std::cos(ang / 3), 0);
    r[1] = Complex(t * std::cos((ang + 2 * pi) / 3), 0);
    r[2] = Complex(t * std::cos((ang + 4 * pi) / 3), 0);
}

void Solver::solveLow(double p, double q, Complex r[3]) {
    double e = 1e-12;
    double d = disc(p, q);

    if (d > e) {
        solve1(p, q, r);
        return;
    }

    if (std::fabs(d) <= e) {
        solve2(q, r);
        return;
    }

    solve3(p, q, r);
}

bool Solver::solve(Cubic &eq, Complex r[3]) {
    double A, B, C;

    if (!eq.norm(A, B, C))
        return false;

    double p = B - A * A / 3;
    double q = 2 * A * A * A / 27 - A * B / 3 + C;

    Complex tmp[3];
    solveLow(p, q, tmp);

    for (int i = 0; i < 3; i++)
        r[i] = Complex(tmp[i].a - A / 3, tmp[i].b);

    return true;
}

int Solver::run() {
    double a, b, c, d;

    std::cout << "ax^3 + bx^2 + cx + d = 0\n";
    std::cout << "Enter a b c d: ";

    if (!(std::cin >> a >> b >> c >> d))
        return 1;

    Cubic eq(a, b, c, d);
    Solver s;
    Complex r[3];

    if (!s.solve(eq, r)) {
        std::cout << "a = 0, non cubic!\n";
        return 0;
    }

    std::cout << "Roots:\n";
    for (int i = 0; i < 3; i++) {
        std::cout << "x" << i + 1 << " = ";
        r[i].print();
        std::cout << "\n";
    }

    return 0;
}
