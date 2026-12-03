#pragma once

#include "Matrix.h"

#include <ostream>

// A square grid of convolution weights with an odd size >= 3.
class Kernel {
public:
    // Throws std::invalid_argument if the matrix has the wrong shape.
    explicit Kernel(const Matrix<double>& weights);

    static Kernel identity();
    static Kernel boxBlur();
    static Kernel gaussianBlur();
    static Kernel gaussianBlur5();   // 5x5 Gaussian
    static Kernel sharpen();
    static Kernel edgeDetect();
    static Kernel emboss();

    int size() const { return weights_.rows(); }
    double operator()(int r, int c) const { return weights_(r, c); }
    double sum() const;

    friend std::ostream& operator<<(std::ostream& os, const Kernel& k);

private:
    Matrix<double> weights_;
};
