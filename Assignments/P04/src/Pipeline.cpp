#include "Pipeline.h"

#include <iostream>
#include <utility>

Pipeline::Pipeline(std::string label) : label_(std::move(label)) {}

void Pipeline::add(std::unique_ptr<Filter> f) {
    if (!f) return;
    filters_.push_back(std::move(f));
}

void Pipeline::apply(Grid& pixels) {
    for (const auto& f : filters_)
        f->apply(pixels);
}

std::string Pipeline::joinedNames() const {
    std::string result;
    for (const auto& f : filters_) {
        if (!result.empty()) result += " -> ";
        result += f->name();   // virtual call, so nested pipelines expand
    }
    return result;
}

std::string Pipeline::name() const { return label_ + "[" + joinedNames() + "]"; }

void Pipeline::printSteps() const {
    std::cout << "FILTERS : " << (filters_.empty() ? "(none)" : joinedNames()) << "\n";
}

int Pipeline::size() const { return static_cast<int>(filters_.size()); }
