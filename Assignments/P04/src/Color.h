#pragma once

#include <ostream>
#include <string>

// An RGB color. Invariant: every channel is always in [0, 255]. The channels
// are private and every result goes through the clamping constructor.
class Color {
public:
    Color() = default;                 // black
    Color(int r, int g, int b);        // clamps each channel

    static Color gray(int level);
    static Color fromHex(const std::string& hex);          // "#ff8000" or "ff8000"
    static Color fromHSL(double h, double s, double l);    // h in degrees; s, l in [0, 1]

    int r() const { return r_; }
    int g() const { return g_; }
    int b() const { return b_; }

    // Returns a copy, not int&: a reference would let a caller store 9000.
    int operator[](int channel) const;

    // Rounded, not truncated: 0.299 + 0.587 + 0.114 in floating point can
    // land a hair under the true value, and truncating would lose a level.
    int luminance() const;

    Color operator+(const Color& other) const;
    Color operator-(const Color& other) const;
    Color operator+(int amount) const;
    Color operator*(double factor) const;
    friend Color operator*(double factor, const Color& c);

    bool operator==(const Color& other) const;
    bool operator!=(const Color& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Color& c);   // rgb(r, g, b)

private:
    int r_ = 0;
    int g_ = 0;
    int b_ = 0;
};
