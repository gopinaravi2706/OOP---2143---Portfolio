#pragma once

#include "Filter.h"

#include <memory>
#include <string>
#include <vector>

// COMPOSITE: a Pipeline owns filters and is itself a Filter, so it can nest.
class Pipeline : public Filter {
public:
    explicit Pipeline(std::string label = "pipeline");

    void add(std::unique_ptr<Filter> f);     // takes ownership; ignores null
    void apply(Grid& pixels) override;       // runs the filters in order
    std::string name() const override;       // label[child -> child]

    void printSteps() const;
    int size() const;

private:
    std::string joinedNames() const;

    std::string label_;
    std::vector<std::unique_ptr<Filter>> filters_;
};
