#include "Rotate.h"

#include <stdexcept>
#include <utility>

Rotate::Rotate(int degrees) : degrees_(degrees) {
    if (degrees != 0 && degrees != 90 && degrees != 180 && degrees != 270)
        throw std::invalid_argument("rotate: degrees must be 0, 90, 180, or 270");
}

void Rotate::apply(Grid& pixels) {
    if (degrees_ == 0 || pixels.empty()) return;

    const int H = pixels.rows();
    const int W = pixels.cols();
    const bool swapsShape = degrees_ != 180;
    Grid result(swapsShape ? W : H, swapsShape ? H : W);

    for (int row = 0; row < H; ++row) {
        for (int col = 0; col < W; ++col) {
            if (degrees_ == 90)
                result(col, H - 1 - row) = pixels(row, col);
            else if (degrees_ == 180)
                result(H - 1 - row, W - 1 - col) = pixels(row, col);
            else  // 270
                result(W - 1 - col, row) = pixels(row, col);
        }
    }
    pixels = std::move(result);
}

std::string Rotate::name() const { return "rotate(" + std::to_string(degrees_) + ")"; }
