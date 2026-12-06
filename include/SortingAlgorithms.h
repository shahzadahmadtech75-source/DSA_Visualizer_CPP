#pragma once
#include <vector>
#include "SortingStep.h"

// Pure algorithm-to-step-list conversion. Never mutates the input.
// Every algorithm uses its own private copy so the returned list is a
// deterministic script of operations ready for playback.
namespace SortingAlgorithms {

    enum class Algorithm {
        Bubble,
        Selection,
        Insertion,
        Merge,
        Quick,
        Heap
    };

    struct Info {
        const char* name;
        const char* best;
        const char* average;
        const char* worst;
        const char* space;
        const char* stability;
        const char* explanation;
    };

    const Info& info(Algorithm a);

    // Returns the pseudocode for the algorithm, one line per entry.
    const std::vector<const char*>& pseudocode(Algorithm a);

    // Generate the step list for the given algorithm.
    std::vector<SortingStep> generate(std::vector<int> values, Algorithm a);

} // namespace SortingAlgorithms