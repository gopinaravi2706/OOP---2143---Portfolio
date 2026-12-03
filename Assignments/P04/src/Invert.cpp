#include "Invert.h"

void Invert::apply(Grid& pixels) {
    pixels.forEach([](Color& c) { c = Color(255, 255, 255) - c; });
}

std::string Invert::name() const { return "invert"; }
