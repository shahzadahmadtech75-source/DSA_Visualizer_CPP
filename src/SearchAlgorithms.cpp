#include "SearchAlgorithms.h"

namespace SearchAlgorithms {

const Info& info(Algorithm a) {
    static const Info linear{
        "Linear Search",
        "O(1)", "O(n)", "O(n)", "O(1)",
        "Checks every element one by one until the target is found. Works on unsorted arrays."
    };
    static const Info binary{
        "Binary Search",
        "O(1)", "O(log n)", "O(log n)", "O(1)",
        "Repeatedly divides a sorted array in half. Requires the array to be sorted."
    };
    return (a == Algorithm::Linear) ? linear : binary;
}

const std::vector<const char*>& pseudocode(Algorithm a) {
    static const std::vector<const char*> linear{
        "for i = 0 to n-1:",
        "  if array[i] == target:",
        "    return i",
        "return -1"
    };
    static const std::vector<const char*> binary{
        "low = 0, high = n-1",
        "while low <= high:",
        "  mid = (low + high) / 2",
        "  if array[mid] == target: return mid",
        "  if array[mid] < target: low = mid + 1",
        "  else: high = mid - 1",
        "return -1"
    };
    return (a == Algorithm::Linear) ? linear : binary;
}

std::vector<SearchStep> generate(const std::vector<int>& arr, int target, Algorithm algo) {
    std::vector<SearchStep> steps;
    int n = static_cast<int>(arr.size());
    if (n == 0) {
        steps.push_back(SearchStep::notFound());
        return steps;
    }

    if (algo == Algorithm::Linear) {
        for (int i = 0; i < n; ++i) {
            steps.push_back(SearchStep::compare(i, arr[i]));
            if (arr[i] == target) {
                steps.push_back(SearchStep::found(i));
                return steps;
            }
        }
        steps.push_back(SearchStep::notFound());
    } 
    else if (algo == Algorithm::Binary) {
        int low = 0;
        int high = n - 1;
        steps.push_back(SearchStep::eliminate(low, high));

        while (low <= high) {
            int mid = low + (high - low) / 2;
            steps.push_back(SearchStep::updateMid(mid));
            steps.push_back(SearchStep::compare(mid, arr[mid]));

            if (arr[mid] == target) {
                steps.push_back(SearchStep::found(mid));
                return steps;
            }
            if (arr[mid] < target) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
            steps.push_back(SearchStep::eliminate(low, high));
        }
        steps.push_back(SearchStep::notFound());
    }
    return steps;
}

} // namespace SearchAlgorithms