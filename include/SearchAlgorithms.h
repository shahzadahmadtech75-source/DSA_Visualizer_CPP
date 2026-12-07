#pragma once
#include <vector>
#include "SearchStep.h"

namespace SearchAlgorithms {

    enum class Algorithm { Linear, Binary };

    struct Info {
        const char* name;
        const char* best;
        const char* average;
        const char* worst;
        const char* space;
        const char* explanation;
    };

    const Info& info(Algorithm a);
    const std::vector<const char*>& pseudocode(Algorithm a);

    // Generates the step script
    std::vector<SearchStep> generate(const std::vector<int>& array, int target, Algorithm algo);

} // namespace SearchAlgorithms