#pragma once

#include "Filter.h"
#include "Kernel.h"

#include <string>

// ADAPTER: makes a Kernel (just numbers) usable wherever a Filter is expected.
class KernelFilter : public Filter {
public:
    KernelFilter(const Kernel& kernel, const std::string& label);

    void apply(Grid& pixels) override;
    std::string name() const override;

private:
    Kernel kernel_;
    std::string label_;
};
