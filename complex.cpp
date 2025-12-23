#include "complex.h"
#include <iostream>
#include <cmath>

Complex::Complex(double x, double y) {
    a = x;
    b = y;
}

void Complex::print() {
    double e = 0.0000000001;

    if (std::fabs(b) < e) {
        std::cout << a;
        return;
    }

    std::cout << a;

    if (b >= 0)
        std::cout << " + ";
    else
        std::cout << " - ";

    std::cout << std::fabs(b) << "i";
}
