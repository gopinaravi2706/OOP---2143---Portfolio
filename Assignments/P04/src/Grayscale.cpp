#include "Grayscale.h"

void Grayscale::apply(Grid& pixels) {
    pixels.forEach([](Color& c) { c = Color::gray(c.luminance()); });
}

std::string Grayscale::name() const { return "grayscale"; }
