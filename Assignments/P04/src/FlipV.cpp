#include "FlipV.h"

#include <utility>

void FlipV::apply(Grid& pixels) {
    const int height = pixels.rows();
    for (int row = 0; row < height / 2; ++row)       // stop at the middle
        for (int col = 0; col < pixels.cols(); ++col)
            std::swap(pixels(row, col), pixels(height - 1 - row, col));
}

std::string FlipV::name() const { return "flipV"; }
