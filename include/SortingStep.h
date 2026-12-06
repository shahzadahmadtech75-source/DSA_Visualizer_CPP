#pragma once
#include <cstddef>

enum class StepKind {
    Compare,
    Swap,
    Set,
    MarkSorted,
    MarkPivot
};

struct SortingStep {
    StepKind kind = StepKind::Compare;
    int      a    = -1;   // primary index (or destination for Set)
    int      b    = -1;   // secondary index
    int      value = 0;   // value used by Set

    static SortingStep compare(int i, int j) { return {StepKind::Compare, i, j, 0}; }
    static SortingStep swap(int i, int j)    { return {StepKind::Swap,    i, j, 0}; }
    static SortingStep set(int k, int v)     { return {StepKind::Set,     k, -1, v}; }
    static SortingStep sorted(int i)         { return {StepKind::MarkSorted, i, -1, 0}; }
    static SortingStep pivot(int i)          { return {StepKind::MarkPivot,  i, -1, 0}; }
};