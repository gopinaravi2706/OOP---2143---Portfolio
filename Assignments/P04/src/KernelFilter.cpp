#include "KernelFilter.h"

#include <algorithm>
#include <cmath>
#include <utility>

KernelFilter::KernelFilter(const Kernel& kernel, const std::string& label)
    : kernel_(kernel), label_(label) {}

std::string KernelFilter::name() const { return label_; }

void KernelFilter::apply(Grid& pixels) {
    const int rows = pixels.rows();
    const int cols = pixels.cols();
    const int half = kernel_.size() / 2;

    Grid result(rows, cols);   // read from pixels, write into result
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            double r = 0, g = 0, b = 0;
            for (int i = 0; i < kernel_.size(); ++i) {
                for (int j = 0; j < kernel_.size(); ++j) {
                    // Past the border, reuse the nearest edge pixel.
                    const int y = std::clamp(row + i - half, 0, rows - 1);
                    const int x = std::clamp(col + j - half, 0, cols - 1);
                    const Color& c = pixels(y, x);
                    const double w = kernel_(i, j);
                    r += w * c.r();
                    g += w * c.g();
                    b += w * c.b();
                }
            }
            // Clamp once, at the end, never partway through the sum.
            result(row, col) = Color(static_cast<int>(std::lround(r)),
                                     static_cast<int>(std::lround(g)),
                                     static_cast<int>(std::lround(b)));
        }
    }
    pixels = std::move(result);
}
