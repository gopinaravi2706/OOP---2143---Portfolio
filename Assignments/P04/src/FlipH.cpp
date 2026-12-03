#include "FlipH.h"

#include <utility>

void FlipH::apply(Grid& pixels) {
    const int width = pixels.cols();
    for (int row = 0; row < pixels.rows(); ++row)
        for (int col = 0; col < width / 2; ++col)    // stop at the middle
            std::swap(pixels(row, col), pixels(row, width - 1 - col));
}

std::string FlipH::name() const { return "flipH"; }
