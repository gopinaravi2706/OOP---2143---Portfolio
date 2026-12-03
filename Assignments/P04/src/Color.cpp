// Color.cpp
//
// Rule of thumb: build every result with the Color(int, int, int)
// constructor. It clamps, so your operators get the invariant for free.

#include "Color.h"

#include <algorithm>   // std::clamp
#include <cctype>      // std::isxdigit
#include <cmath>       // std::lround
#include <stdexcept>

namespace {
// Clamp while still a double, so a huge factor can't overflow the integer.
int roundChannel(double v) {
    return static_cast<int>(std::lround(std::clamp(v, 0.0, 255.0)));
}
}  // namespace

// ---- provided ----

int Color::clamp(int value) {
    return std::clamp(value, 0, 255);
}

Color::Color() = default;

Color::Color(int r, int g, int b) : r_(clamp(r)), g_(clamp(g)), b_(clamp(b)) {}

int Color::r() const { return r_; }
int Color::g() const { return g_; }
int Color::b() const { return b_; }

Color Color::gray(int level) { return Color(level, level, level); }

Color Color::fromHex(const std::string& hex) {
    const std::string digits = (!hex.empty() && hex[0] == '#') ? hex.substr(1) : hex;
    const bool allHex = std::all_of(digits.begin(), digits.end(),
                                    [](unsigned char ch) { return std::isxdigit(ch) != 0; });
    if (digits.size() != 6 || !allHex)
        throw std::invalid_argument("bad hex color '" + hex + "'");

    auto channel = [&digits](std::size_t start) {
        return std::stoi(digits.substr(start, 2), nullptr, 16);
    };
    return Color(channel(0), channel(2), channel(4));
}

Color Color::fromHSL(double h, double s, double l) {
    h = std::fmod(h, 360.0);
    if (h < 0) h += 360.0;
    s = std::clamp(s, 0.0, 1.0);
    l = std::clamp(l, 0.0, 1.0);

    const double chroma = (1.0 - std::fabs(2.0 * l - 1.0)) * s;
    const double sector = h / 60.0;
    const double x = chroma * (1.0 - std::fabs(std::fmod(sector, 2.0) - 1.0));

    double r = 0, g = 0, b = 0;
    if      (sector < 1) { r = chroma; g = x; }
    else if (sector < 2) { r = x; g = chroma; }
    else if (sector < 3) { g = chroma; b = x; }
    else if (sector < 4) { g = x; b = chroma; }
    else if (sector < 5) { r = x; b = chroma; }
    else                 { r = chroma; b = x; }

    const double m = l - chroma / 2.0;
    return Color(roundChannel((r + m) * 255), roundChannel((g + m) * 255),
                 roundChannel((b + m) * 255));
}

int Color::operator[](int channel) const {
    switch (channel) {
        case 0: return r_;
        case 1: return g_;
        case 2: return b_;
        default: throw std::out_of_range("Color channel must be 0, 1, or 2");
    }
}

int Color::luminance() const {
    return static_cast<int>(std::lround(0.299 * r_ + 0.587 * g_ + 0.114 * b_));
}

Color Color::operator+(const Color& o) const { return Color(r_ + o.r_, g_ + o.g_, b_ + o.b_); }

Color Color::operator-(const Color& o) const { return Color(r_ - o.r_, g_ - o.g_, b_ - o.b_); }

Color Color::operator+(int delta) const {
    // Limit amount first so the addition can't overflow.
    const int a = std::clamp(delta, -255, 255);
    return Color(r_ + a, g_ + a, b_ + a);
}

Color Color::operator*(double factor) const {
    return Color(roundChannel(r_ * factor), roundChannel(g_ * factor),
                 roundChannel(b_ * factor));
}

Color operator*(double factor, const Color& c) { return c * factor; }

bool Color::operator==(const Color& o) const { return r_ == o.r_ && g_ == o.g_ && b_ == o.b_; }

bool Color::operator!=(const Color& o) const { return !(*this == o); }

std::ostream& operator<<(std::ostream& os, const Color& c) {
    return os << "rgb(" << c.r_ << ", " << c.g_ << ", " << c.b_ << ")";
}
