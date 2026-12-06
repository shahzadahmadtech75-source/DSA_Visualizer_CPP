#pragma once

struct SortingStatistics {
    long long comparisons  = 0;
    long long swaps        = 0;
    long long writes       = 0;
    long long stepsDone    = 0;
    long long stepsTotal   = 0;

    void reset() { *this = {}; }
};