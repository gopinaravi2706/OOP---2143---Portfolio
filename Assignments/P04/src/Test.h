#pragma once

#include <cmath>
#include <iostream>
#include <string>

// A tiny test harness built from function templates.
class Test {
public:
    // Works for any types that support == and <<.
    template <typename A, typename E>
    void check(const std::string& what, const A& actual, const E& expected) {
        if (actual == expected) { pass(what); return; }
        std::cout << "FAIL " << what << ": expected " << expected << ", got " << actual << "\n";
        ++failed_;
    }

    void checkNear(const std::string& what, double actual, double expected, double eps = 1e-9) {
        if (std::fabs(actual - expected) <= eps) { pass(what); return; }
        std::cout << "FAIL " << what << ": expected " << expected << ", got " << actual << "\n";
        ++failed_;
    }

    // Passes only if f() throws an Ex.
    template <typename Ex, typename F>
    void checkThrows(const std::string& what, F f) {
        try {
            f();
        } catch (const Ex&) {
            pass(what);
            return;
        } catch (...) {
            std::cout << "FAIL " << what << ": threw the wrong type\n";
            ++failed_;
            return;
        }
        std::cout << "FAIL " << what << ": did not throw\n";
        ++failed_;
    }

    // Prints the totals. Returns 0 if everything passed, 1 otherwise.
    int report() const {
        std::cout << (failed_ == 0 ? "ALL PASS: " : "SOME FAIL: ")
                  << passed_ << " passed, " << failed_ << " failed\n";
        return failed_ == 0 ? 0 : 1;
    }

private:
    void pass(const std::string& what) {
        std::cout << "PASS " << what << "\n";
        ++passed_;
    }

    int passed_ = 0;
    int failed_ = 0;
};
