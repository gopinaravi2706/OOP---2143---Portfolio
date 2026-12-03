#pragma once

#include "Color.h"
#include "Matrix.h"

#include <ostream>
#include <string>

// A 2D grid of colors: grid(row, col), top-left is (0, 0).
using Grid = Matrix<Color>;

// -----------------------------------------------------------------------
// Image — an RGB image you can load, change, and save.  (provided)
//
// This is the P02 Image, minus toGrayscale(). You may use your own P02
// Image.cpp instead of the provided one (delete toGrayscale from it).
//
// Design notes:
//   * The pixels are private. The only ways in are at() (bounds-checked)
//     and pixels() (whole-grid access, used by the filter pipeline).
//   * width() and height() are COMPUTED from the grid, not stored in
//     separate member variables. If a later filter rotates the grid,
//     the width and height can never be stale. One source of truth.
//   * Errors are reported by throwing exceptions, not by printing.
//     Image doesn't know whether it's running in a terminal, a test, or
//     a GUI, so it lets the caller decide what to do (see main.cpp).
// -----------------------------------------------------------------------
class Image {
public:
    // A width x height image, all black. Throws std::invalid_argument if
    // either dimension is less than 1.
    Image(int width, int height);

    // Static factory: reads any format stb_image supports (PNG, JPG, BMP...)
    // and converts it to 3-channel RGB.
    // Throws std::runtime_error if the file can't be read.
    static Image load(const std::string& filename);

    // Writes the image. The format comes from the extension:
    //   .jpg / .jpeg -> JPEG (jpegQuality 1-100)
    //   .bmp         -> BMP
    //   anything else -> PNG
    // Throws std::runtime_error if the file can't be written.
    void save(const std::string& filename, int jpegQuality = 90) const;

    int width() const;    // number of columns
    int height() const;   // number of rows

    // Bounds-checked pixel access. Throws std::out_of_range.
    Color&       at(int row, int col);
    const Color& at(int row, int col) const;

    // Direct access to the whole grid. Filters receive this Grid& and
    // change it in place (Rotate even changes its shape).
    Grid&       pixels();
    const Grid& pixels() const;

    // P03 change: toGrayscale() is gone. It is now the Grayscale filter.
    // See "Why toGrayscale moved" in the README.

    // Prints a short summary: Image(546 x 640)
    friend std::ostream& operator<<(std::ostream& os, const Image& img);

private:
    Grid pixels_;
};
