// Tests.cpp — unit tests for Matrix, Color, Kernel, and Pipeline.
//
// The tests marked PROVIDED are written for you; they fail until your
// code is right, so use them as a checklist. Then write your own in the
// YOUR TESTS section (see the README for how many and what kind).
//
//   ./build/imgtool --test

#include "Tests.h"

#include "Color.h"
#include "FilterFactory.h"
#include "Kernel.h"
#include "KernelFilter.h"
#include "Matrix.h"
#include "Pipeline.h"
#include "Test.h"

#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

void provided(TestReport& t) {
    // ---- Matrix<int> ----
    Matrix<int> m(2, 3, {1, 2, 3,
                         4, 5, 6});
    t.check("Matrix rows", m.rows(), 2);
    t.check("Matrix cols", m.cols(), 3);
    t.check("Matrix at(1, 2)", m.at(1, 2), 6);
    t.checkThrows<std::out_of_range>("Matrix at(2, 0) throws", [&] { m.at(2, 0); });
    t.checkThrows<std::invalid_argument>("Matrix wrong value count throws",
                                         [] { Matrix<int>(2, 2, {1, 2, 3}); });

    Matrix<int> doubled = m;
    doubled.forEach([](int& x) { x *= 2; });
    t.check("Matrix forEach doubles", doubled, Matrix<int>(2, 3, {2, 4, 6, 8, 10, 12}));

    // ---- Color ----
    t.check("Color clamps in constructor", Color(300, -5, 128), Color(255, 0, 128));
    t.check("Color + int clamps", Color(250, 10, 0) + 10, Color(255, 20, 10));
    t.check("Color * 0.5", Color(200, 100, 51) * 0.5, Color(100, 50, 26));
    t.check("Color fromHex", Color::fromHex("#ff8000"), Color(255, 128, 0));
    t.checkThrows<std::invalid_argument>("Color fromHex bad input throws",
                                         [] { Color::fromHex("#ff80"); });
    t.check("Color operator[] green", Color(1, 2, 3)[1], 2);

    // ---- Kernel ----
    t.checkNear("sharpen sums to 1", Kernel::sharpen().sum(), 1.0);
    t.checkNear("edgeDetect sums to 0", Kernel::edgeDetect().sum(), 0.0);
    t.checkThrows<std::invalid_argument>("2x2 kernel throws",
                                         [] { Kernel(Matrix<double>(2, 2)); });

    // ---- Pipeline (Composite) ----
    auto inner = std::make_unique<Pipeline>("inner");
    inner->add(FilterFactory::create({"invert", 0}));
    Pipeline outer("outer");
    outer.add(FilterFactory::create({"brighten", 10}));
    outer.add(std::move(inner));
    t.check("nested pipeline name", outer.name(),
            std::string("outer[brighten(10) -> inner[invert]]"));

    Grid g(1, 1, Color(0, 0, 0));
    outer.apply(g);   // brighten 10 -> (10,10,10), invert -> (245,245,245)
    t.check("nested pipeline applies in order", g(0, 0), Color(245, 245, 245));
}

template <typename T>
std::string text(const T& value) {
    std::ostringstream out;
    out << value;
    return out.str();
}

// Runs one registered filter on a copy of the grid.
Grid run(const Operation& op, Grid g) {
    FilterFactory::create(op)->apply(g);
    return g;
}

void matrixTests(TestReport& t) {
    Matrix<int> m(2, 3, {1, 2, 3, 4, 5, 6});
    t.check("Matrix last element", m.at(1, 2), 6);
    t.check("Matrix output", text(m), std::string("[1, 2, 3]\n[4, 5, 6]"));
    t.checkThrows<std::out_of_range>("Matrix row too big", [&] { m.at(2, 0); });
    t.checkThrows<std::out_of_range>("Matrix negative index", [&] { m.at(-1, 0); });
    t.checkThrows<std::invalid_argument>("Matrix wrong value count",
                                         [] { Matrix<int>(2, 2, {1, 2, 3}); });

    const Matrix<int> none;
    t.check("empty Matrix", none.empty(), true);
    t.check("empty Matrix rows", none.rows(), 0);
    t.checkThrows<std::out_of_range>("empty Matrix at", [&] { none.at(0, 0); });

    Matrix<double> d(2, 2, 1.5);
    d.forEach([](double& x) { x *= 2; });
    t.checkNear("Matrix<double> forEach", d(1, 1), 3.0);

    Matrix<Color> c(2, 2, Color::gray(7));
    t.check("Matrix<Color> fill", c.at(1, 0), Color(7, 7, 7));
    Matrix<Color> copy = c;
    t.check("Matrix copy is equal", copy == c, true);
    copy(0, 0) = Color(1, 2, 3);
    t.check("Matrix copy is independent", copy != c, true);
    t.check("Matrix shape matters",
            Matrix<int>(1, 4, 0) != Matrix<int>(2, 2, 0), true);

    const Matrix<std::string> words = m.map([](int x) { return std::to_string(x * 10); });
    t.check("Matrix map changes type", words.at(1, 2), std::string("60"));
}

void colorTests(TestReport& t) {
    const Color c(10, 100, 200);
    t.check("Color clamps both ends", Color(-5, 300, 128), Color(0, 255, 128));
    t.check("Color gray", Color::gray(40), Color(40, 40, 40));
    t.check("Color fromHex", Color::fromHex("#ff8000"), Color(255, 128, 0));
    t.check("Color fromHex without #", Color::fromHex("0A0b0C"), Color(10, 11, 12));
    t.checkThrows<std::invalid_argument>("fromHex too short", [] { Color::fromHex("#fff"); });
    t.checkThrows<std::invalid_argument>("fromHex bad digit", [] { Color::fromHex("#gg0000"); });
    t.check("Color [0]", c[0], 10);
    t.check("Color [1]", c[1], 100);
    t.check("Color [2]", c[2], 200);
    t.checkThrows<std::out_of_range>("Color [3]", [&] { c[3]; });
    t.checkThrows<std::out_of_range>("Color [-1]", [&] { c[-1]; });
    t.check("Color luminance", c.luminance(), 84);
    t.check("white luminance", Color::gray(255).luminance(), 255);
    t.check("Color + Color clamps", c + Color(250, 1, 100), Color(255, 101, 255));
    t.check("Color - Color clamps", c - Color(20, 1, 100), Color(0, 99, 100));
    t.check("Color + int", c + 60, Color(70, 160, 255));
    t.check("Color + negative int", c + -60, Color(0, 40, 140));
    t.check("Color * 0.5", Color(200, 100, 51) * 0.5, Color(100, 50, 26));
    t.check("double * Color", 2.0 * c, Color(20, 200, 255));
    t.check("Color * negative", c * -1.0, Color());
    t.check("Color ==", c == Color(10, 100, 200), true);
    t.check("Color !=", c != Color(10, 100, 201), true);
    t.check("Color output", text(Color(255, 128, 0)), std::string("rgb(255, 128, 0)"));
    t.check("HSL red", Color::fromHSL(0, 1, 0.5), Color(255, 0, 0));
    t.check("HSL green", Color::fromHSL(120, 1, 0.5), Color(0, 255, 0));
    t.check("HSL gray", Color::fromHSL(0, 0, 0.5), Color(128, 128, 128));
}

void kernelTests(TestReport& t) {
    t.checkNear("identity sum", Kernel::identity().sum(), 1.0);
    t.checkNear("boxBlur sum", Kernel::boxBlur().sum(), 1.0);
    t.checkNear("gaussianBlur sum", Kernel::gaussianBlur().sum(), 1.0);
    t.checkNear("sharpen sum", Kernel::sharpen().sum(), 1.0);
    t.checkNear("edgeDetect sum", Kernel::edgeDetect().sum(), 0.0);
    t.checkNear("emboss sum", Kernel::emboss().sum(), 1.0);
    t.checkThrows<std::invalid_argument>("Kernel not square",
                                         [] { Kernel(Matrix<double>(3, 5)); });
    t.checkThrows<std::invalid_argument>("Kernel even size",
                                         [] { Kernel(Matrix<double>(4, 4)); });
    t.checkThrows<std::invalid_argument>("Kernel too small",
                                         [] { Kernel(Matrix<double>(1, 1)); });
    t.check("Kernel output", text(Kernel::identity()), std::string("[0, 0, 0]\n[0, 1, 0]\n[0, 0, 0]"));

    t.check("5x5 size", Kernel::gaussianBlur5().size(), 5);
    t.checkNear("5x5 sum", Kernel::gaussianBlur5().sum(), 1.0);
    Grid dot(5, 5);
    dot(2, 2) = Color::gray(256 - 1);
    KernelFilter(Kernel::gaussianBlur5(), "g5").apply(dot);
    t.check("5x5 center", dot(2, 2), Color::gray(36));   // round(255 * 36 / 256)
    t.check("5x5 border unchanged", dot(0, 0), Color());
}

void filterTests(TestReport& t) {
    const Color a(10, 0, 0), b(20, 0, 0), c(30, 0, 0), d(40, 0, 0);
    const Grid g(2, 2, {a, b, c, d});

    t.check("flipH", run({"flipH", 0}, g), Grid(2, 2, {b, a, d, c}));
    t.check("flipV", run({"flipV", 0}, g), Grid(2, 2, {c, d, a, b}));
    t.check("rotate 90", run({"rotate", 90}, g), Grid(2, 2, {c, a, d, b}));
    t.check("rotate 180", run({"rotate", 180}, g), Grid(2, 2, {d, c, b, a}));
    t.check("rotate 270", run({"rotate", 270}, g), Grid(2, 2, {b, d, a, c}));
    const Grid wide(1, 3, {a, b, c});
    t.check("rotate 90 changes shape", run({"rotate", 90}, wide), Grid(3, 1, {a, b, c}));
    t.check("invert", run({"invert", 0}, Grid(1, 1, Color(0, 100, 255))),
            Grid(1, 1, Color(255, 155, 0)));
    t.check("grayscale", run({"grayscale", 0}, Grid(1, 1, Color(10, 100, 200))),
            Grid(1, 1, Color::gray(84)));
    t.check("sharpen on flat is unchanged", run({"sharpen", 0}, Grid(3, 3, a)), Grid(3, 3, a));
    t.check("edgeDetect flat center is black", run({"edgeDetect", 0}, Grid(3, 3, d))(1, 1), Color());

    Grid spot(3, 3);
    spot(1, 1) = Color::gray(90);
    t.check("blur averages the center", run({"blur", 0}, spot)(1, 1), Color::gray(10));

    // The -1 weights must not be clamped partway through the sum.
    Grid peak(3, 3, Color::gray(100));
    peak(1, 1) = Color::gray(120);
    t.check("sharpen center", run({"sharpen", 0}, peak)(1, 1), Color::gray(200));

    auto inner = std::make_unique<Pipeline>("inner");
    inner->add(FilterFactory::create({"flipH", 0}));
    Pipeline outer("outer");
    outer.add(std::move(inner));
    outer.add(FilterFactory::create({"flipV", 0}));
    t.check("nested name", outer.name(), std::string("outer[inner[flipH] -> flipV]"));
    Grid nested = g;
    outer.apply(nested);
    t.check("nested apply", nested, Grid(2, 2, {d, c, b, a}));

    t.check("sketch name", FilterFactory::create({"sketch", 0})->name(),
            std::string("sketch[grayscale -> edgeDetect -> invert]"));
    t.check("soft name", FilterFactory::create({"soft", 0})->name(),
            std::string("soft[gaussian -> gaussian -> brighten(15)]"));
    t.check("relief name", FilterFactory::create({"relief", 0})->name(),
            std::string("relief[grayscale -> gaussian -> emboss -> sharpen]"));
    t.checkThrows<std::invalid_argument>("unknown preset",
                                         [] { FilterFactory::create({"nope", 0}); });
}

void yours(TestReport& t) {
    matrixTests(t);
    colorTests(t);
    kernelTests(t);
    filterTests(t);
}

}  // namespace

bool runAllTests() {
    TestReport t;
    provided(t);
    yours(t);
    return t.summary();
}
