#include "SortingAlgorithms.h"
#include <algorithm>
#include <utility>

namespace SortingAlgorithms {

const Info& info(Algorithm a) {
    static const Info bubble{
        "Bubble Sort",
        "O(n)",
        "O(n\u00B2)",
        "O(n\u00B2)",
        "O(1)",
        "Stable",
        "Repeatedly compares adjacent elements and swaps them if they are out of order. "
        "Each pass bubbles the largest remaining element to the end."
    };
    static const Info selection{
        "Selection Sort",
        "O(n\u00B2)",
        "O(n\u00B2)",
        "O(n\u00B2)",
        "O(1)",
        "Not stable",
        "Repeatedly finds the minimum of the unsorted suffix and swaps it to the front."
    };
    static const Info insertion{
        "Insertion Sort",
        "O(n)",
        "O(n\u00B2)",
        "O(n\u00B2)",
        "O(1)",
        "Stable",
        "Builds a sorted prefix one element at a time by shifting larger elements right "
        "and inserting the new key into its proper place."
    };
    static const Info merge{
        "Merge Sort",
        "O(n log n)",
        "O(n log n)",
        "O(n log n)",
        "O(n)",
        "Stable",
        "Recursively splits the array in half, sorts each half, and merges them back together."
    };
    static const Info quick{
        "Quick Sort",
        "O(n log n)",
        "O(n log n)",
        "O(n\u00B2)",
        "O(log n)",
        "Not stable",
        "Partitions the array around a pivot so smaller elements are on the left and larger "
        "on the right, then recurses on each side."
    };
    static const Info heap{
        "Heap Sort",
        "O(n log n)",
        "O(n log n)",
        "O(n log n)",
        "O(1)",
        "Not stable",
        "Builds a max-heap from the array, then repeatedly swaps the root to the end and "
        "re-heapifies the remaining elements."
    };

    switch (a) {
        case Algorithm::Bubble:    return bubble;
        case Algorithm::Selection: return selection;
        case Algorithm::Insertion: return insertion;
        case Algorithm::Merge:     return merge;
        case Algorithm::Quick:     return quick;
        case Algorithm::Heap:      return heap;
    }
    return bubble;
}

const std::vector<const char*>& pseudocode(Algorithm a) {
    static const std::vector<const char*> bubble{
        "for i from 0 to n-1:",
        "  for j from 0 to n-2-i:",
        "    if a[j] > a[j+1]:",
        "      swap(a[j], a[j+1])"
    };
    static const std::vector<const char*> selection{
        "for i from 0 to n-1:",
        "  min = i",
        "  for j from i+1 to n-1:",
        "    if a[j] < a[min]: min = j",
        "  swap(a[i], a[min])"
    };
    static const std::vector<const char*> insertion{
        "for i from 1 to n-1:",
        "  key = a[i]",
        "  j = i - 1",
        "  while j >= 0 and a[j] > key:",
        "    a[j+1] = a[j]; j = j - 1",
        "  a[j+1] = key"
    };
    static const std::vector<const char*> merge{
        "mergeSort(lo, hi):",
        "  if lo >= hi: return",
        "  mid = (lo + hi) / 2",
        "  mergeSort(lo, mid)",
        "  mergeSort(mid+1, hi)",
        "  merge(lo, mid, hi)"
    };
    static const std::vector<const char*> quick{
        "quickSort(lo, hi):",
        "  if lo >= hi: return",
        "  p = partition(lo, hi)",
        "  quickSort(lo, p-1)",
        "  quickSort(p+1, hi)"
    };
    static const std::vector<const char*> heap{
        "buildMaxHeap(a)",
        "for i from n-1 down to 1:",
        "  swap(a[0], a[i])",
        "  heapify(a, 0, i)"
    };

    switch (a) {
        case Algorithm::Bubble:    return bubble;
        case Algorithm::Selection: return selection;
        case Algorithm::Insertion: return insertion;
        case Algorithm::Merge:     return merge;
        case Algorithm::Quick:     return quick;
        case Algorithm::Heap:      return heap;
    }
    return bubble;
}

namespace {

// ---------- Bubble ----------
std::vector<SortingStep> bubble(std::vector<int> v) {
    std::vector<SortingStep> out;
    const int n = static_cast<int>(v.size());
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; ++j) {
            out.push_back(SortingStep::compare(j, j + 1));
            if (v[j] > v[j + 1]) {
                std::swap(v[j], v[j + 1]);
                out.push_back(SortingStep::swap(j, j + 1));
                swapped = true;
            }
        }
        out.push_back(SortingStep::sorted(n - 1 - i));
        if (!swapped) break;
    }
    for (int i = 0; i < n; ++i) out.push_back(SortingStep::sorted(i));
    return out;
}

// ---------- Selection ----------
std::vector<SortingStep> selection(std::vector<int> v) {
    std::vector<SortingStep> out;
    const int n = static_cast<int>(v.size());
    for (int i = 0; i < n - 1; ++i) {
        int m = i;
        for (int j = i + 1; j < n; ++j) {
            out.push_back(SortingStep::compare(j, m));
            if (v[j] < v[m]) m = j;
        }
        if (m != i) {
            std::swap(v[i], v[m]);
            out.push_back(SortingStep::swap(i, m));
        }
        out.push_back(SortingStep::sorted(i));
    }
    for (int i = 0; i < n; ++i) out.push_back(SortingStep::sorted(i));
    return out;
}

// ---------- Insertion ----------
std::vector<SortingStep> insertion(std::vector<int> v) {
    std::vector<SortingStep> out;
    const int n = static_cast<int>(v.size());
    for (int i = 1; i < n; ++i) {
        int key = v[i];
        int j = i - 1;
        while (j >= 0) {
            out.push_back(SortingStep::compare(j, j + 1));
            if (v[j] > key) {
                v[j + 1] = v[j];
                out.push_back(SortingStep::set(j + 1, v[j]));
                --j;
            } else break;
        }
        v[j + 1] = key;
        out.push_back(SortingStep::set(j + 1, key));
    }
    for (int i = 0; i < n; ++i) out.push_back(SortingStep::sorted(i));
    return out;
}

// ---------- Merge ----------
void mergeRange(std::vector<int>& v, int lo, int mid, int hi, std::vector<SortingStep>& out) {
    std::vector<int> left(v.begin() + lo, v.begin() + mid + 1);
    std::vector<int> right(v.begin() + mid + 1, v.begin() + hi + 1);
    size_t i = 0, j = 0;
    int k = lo;
    while (i < left.size() && j < right.size()) {
        out.push_back(SortingStep::compare(lo + static_cast<int>(i), mid + 1 + static_cast<int>(j)));
        if (left[i] <= right[j]) {
            v[k] = left[i++];
            out.push_back(SortingStep::set(k, v[k]));
        } else {
            v[k] = right[j++];
            out.push_back(SortingStep::set(k, v[k]));
        }
        ++k;
    }
    while (i < left.size())  { v[k] = left[i++]; out.push_back(SortingStep::set(k, v[k])); ++k; }
    while (j < right.size()) { v[k] = right[j++]; out.push_back(SortingStep::set(k, v[k])); ++k; }
}

void mergeSortRec(std::vector<int>& v, int lo, int hi, std::vector<SortingStep>& out) {
    if (lo >= hi) return;
    int mid = (lo + hi) / 2;
    mergeSortRec(v, lo, mid, out);
    mergeSortRec(v, mid + 1, hi, out);
    mergeRange(v, lo, mid, hi, out);
}

std::vector<SortingStep> merge(std::vector<int> v) {
    std::vector<SortingStep> out;
    mergeSortRec(v, 0, static_cast<int>(v.size()) - 1, out);
    for (int i = 0; i < static_cast<int>(v.size()); ++i)
        out.push_back(SortingStep::sorted(i));
    return out;
}

// ---------- Quick (Lomuto partition) ----------
int partitionLomuto(std::vector<int>& v, int lo, int hi, std::vector<SortingStep>& out) {
    int pivot = v[hi];
    out.push_back(SortingStep::pivot(hi));
    int i = lo - 1;
    for (int j = lo; j < hi; ++j) {
        out.push_back(SortingStep::compare(j, hi));
        if (v[j] <= pivot) {
            ++i;
            std::swap(v[i], v[j]);
            out.push_back(SortingStep::swap(i, j));
        }
    }
    std::swap(v[i + 1], v[hi]);
    out.push_back(SortingStep::swap(i + 1, hi));
    return i + 1;
}

void quickSortRec(std::vector<int>& v, int lo, int hi, std::vector<SortingStep>& out) {
    if (lo >= hi) return;
    int p = partitionLomuto(v, lo, hi, out);
    quickSortRec(v, lo, p - 1, out);
    quickSortRec(v, p + 1, hi, out);
}

std::vector<SortingStep> quick(std::vector<int> v) {
    std::vector<SortingStep> out;
    quickSortRec(v, 0, static_cast<int>(v.size()) - 1, out);
    for (int i = 0; i < static_cast<int>(v.size()); ++i)
        out.push_back(SortingStep::sorted(i));
    return out;
}

// ---------- Heap ----------
void siftDown(std::vector<int>& v, int i, int n, std::vector<SortingStep>& out) {
    while (true) {
        int l = 2 * i + 1;
        int r = 2 * i + 2;
        int largest = i;
        if (l < n) {
            out.push_back(SortingStep::compare(l, largest));
            if (v[l] > v[largest]) largest = l;
        }
        if (r < n) {
            out.push_back(SortingStep::compare(r, largest));
            if (v[r] > v[largest]) largest = r;
        }
        if (largest == i) break;
        std::swap(v[i], v[largest]);
        out.push_back(SortingStep::swap(i, largest));
        i = largest;
    }
}

std::vector<SortingStep> heap(std::vector<int> v) {
    std::vector<SortingStep> out;
    const int n = static_cast<int>(v.size());
    for (int i = n / 2 - 1; i >= 0; --i) siftDown(v, i, n, out);
    for (int i = n - 1; i > 0; --i) {
        std::swap(v[0], v[i]);
        out.push_back(SortingStep::swap(0, i));
        out.push_back(SortingStep::sorted(i));
        siftDown(v, 0, i, out);
    }
    if (n > 0) out.push_back(SortingStep::sorted(0));
    return out;
}

} // namespace

std::vector<SortingStep> generate(std::vector<int> values, Algorithm a) {
    switch (a) {
        case Algorithm::Bubble:    return bubble(std::move(values));
        case Algorithm::Selection: return selection(std::move(values));
        case Algorithm::Insertion: return insertion(std::move(values));
        case Algorithm::Merge:     return merge(std::move(values));
        case Algorithm::Quick:     return quick(std::move(values));
        case Algorithm::Heap:      return heap(std::move(values));
    }
    return {};
}

} // namespace SortingAlgorithms