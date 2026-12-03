#include "Brighten.h"

Brighten::Brighten(int amount) : amount_(amount) {}

std::string Brighten::name() const {
    return "brighten(" + std::to_string(amount_) + ")";
}

void Brighten::apply(Grid& pixels) {
    pixels.forEach([this](Color& c) { c = c + amount_; });
}
