// FilterFactory.cpp — the name -> Creator registry.

#include "FilterFactory.h"

#include "Brighten.h"
#include "FlipH.h"
#include "FlipV.h"
#include "Grayscale.h"
#include "Invert.h"
#include "KernelFilter.h"
#include "Pipeline.h"
#include "Rotate.h"

#include <stdexcept>

namespace {

// A Creator for a Kernel wrapped in the adapter.
FilterFactory::Creator kernel(const Kernel& k, const std::string& label) {
    return [k, label](const Operation&) { return std::make_unique<KernelFilter>(k, label); };
}

// A Creator that builds a named Pipeline from a list of steps. Captures by
// value because the lambda runs long after preset() has returned.
FilterFactory::Creator preset(const std::string& label, const std::vector<Operation>& steps) {
    return [label, steps](const Operation&) {
        auto pipeline = std::make_unique<Pipeline>(label);
        for (const Operation& step : steps)
            pipeline->add(FilterFactory::create(step));
        return pipeline;
    };
}

}  // namespace

const std::map<std::string, FilterFactory::Creator>& FilterFactory::registry() {
    static const std::map<std::string, Creator> table = {
        // single filters
        {"brighten",  [](const Operation& op) { return std::make_unique<Brighten>(op.value); }},
        {"grayscale", [](const Operation&)    { return std::make_unique<Grayscale>(); }},
        {"flipH",     [](const Operation&)    { return std::make_unique<FlipH>(); }},
        {"flipV",     [](const Operation&)    { return std::make_unique<FlipV>(); }},
        {"rotate",    [](const Operation& op) { return std::make_unique<Rotate>(op.value); }},
        {"invert",    [](const Operation&)    { return std::make_unique<Invert>(); }},

        // kernel filters
        {"blur",       kernel(Kernel::boxBlur(), "blur")},
        {"gaussian",   kernel(Kernel::gaussianBlur(), "gaussian")},
        {"sharpen",    kernel(Kernel::sharpen(), "sharpen")},
        {"edgeDetect", kernel(Kernel::edgeDetect(), "edgeDetect")},
        {"emboss",     kernel(Kernel::emboss(), "emboss")},

        // presets
        {"sketch", preset("sketch", {{"grayscale", 0}, {"edgeDetect", 0}, {"invert", 0}})},
        {"soft",   preset("soft",   {{"gaussian", 0}, {"gaussian", 0}, {"brighten", 15}})},
        {"relief", preset("relief", {{"grayscale", 0}, {"gaussian", 0}, {"emboss", 0},
                                     {"sharpen", 0}})},
    };
    return table;
}

std::unique_ptr<Filter> FilterFactory::create(const Operation& op) {
    const auto& table = registry();
    auto it = table.find(op.name);
    if (it == table.end())
        throw std::invalid_argument("no filter named '" + op.name + "'");
    return it->second(op);
}

std::vector<std::string> FilterFactory::names() {
    std::vector<std::string> result;
    for (const auto& entry : registry())
        result.push_back(entry.first);
    return result;
}
