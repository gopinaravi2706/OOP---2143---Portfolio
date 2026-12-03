// Kernel.cpp

#include "Kernel.h"

#include <stdexcept>
#include <utility>

Kernel::Kernel(Matrix<double> weights) : weights_(std::move(weights)) {
    const int n = weights_.rows();
    if (n != weights_.cols() || n < 3 || n % 2 == 0)
        throw std::invalid_argument("Kernel must be square with an odd size >= 3");
}

int Kernel::size() const { return weights_.rows(); }

double Kernel::operator()(int r, int c) const { return weights_(r, c); }

double Kernel::sum() const {
    double total = 0.0;
    for (double w : weights_) total += w;
    return total;
}

// ---- Named kernels. Values are in the README's kernel table. ----
//
// The initializer-list constructor makes these short:
//   return Kernel(Matrix<double>(3, 3, {0, 0, 0,
//                                       0, 1, 0,
//                                       0, 0, 0}));

Kernel Kernel::identity() {
    return Kernel(Matrix<double>(3, 3, {0, 0, 0,
                                        0, 1, 0,
                                        0, 0, 0}));
}

Kernel Kernel::boxBlur() {
    return Kernel(Matrix<double>(3, 3, 1.0 / 9.0));
}

Kernel Kernel::gaussianBlur() {
    Matrix<double> m(3, 3, {1, 2, 1,
                            2, 4, 2,
                            1, 2, 1});
    m.forEach([](double& w) { w /= 16.0; });
    return Kernel(m);
}

Kernel Kernel::gaussianBlur5() {
    Matrix<double> m(5, 5, {1,  4,  6,  4, 1,
                            4, 16, 24, 16, 4,
                            6, 24, 36, 24, 6,
                            4, 16, 24, 16, 4,
                            1,  4,  6,  4, 1});
    m.forEach([](double& w) { w /= 256.0; });
    return Kernel(m);
}

Kernel Kernel::sharpen() {
    return Kernel(Matrix<double>(3, 3, { 0, -1,  0,
                                        -1,  5, -1,
                                         0, -1,  0}));
}

Kernel Kernel::edgeDetect() {
    return Kernel(Matrix<double>(3, 3, {-1, -1, -1,
                                        -1,  8, -1,
                                        -1, -1, -1}));
}

Kernel Kernel::emboss() {
    return Kernel(Matrix<double>(3, 3, {-2, -1, 0,
                                        -1,  1, 1,
                                         0,  1, 2}));
}

std::ostream& operator<<(std::ostream& os, const Kernel& k) { return os << k.weights_; }
