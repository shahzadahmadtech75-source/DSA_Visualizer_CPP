#pragma once
#include <cstddef>

enum class SearchStepKind {
    Compare,       // Checking array[a] against target
    Eliminate,     // Discarding range (for Binary Search)
    UpdateMid,     // Moving the mid pointer
    Found,         // Target found at index a
    NotFound       // Reached the end of search
};

struct SearchStep {
    SearchStepKind kind;
    int a = -1;       // Primary index (current, or found index)
    int mid = -1;     // For binary search mid pointer
    int low = -1;     // For binary search low bound
    int high = -1;    // For binary search high bound
    int value = 0;    // Value being compared

    static SearchStep compare(int idx, int val) 
        { return {SearchStepKind::Compare, idx, -1, -1, -1, val}; }
    static SearchStep eliminate(int newLow, int newHigh) 
        { return {SearchStepKind::Eliminate, -1, -1, newLow, newHigh, 0}; }
    static SearchStep updateMid(int midIdx) 
        { return {SearchStepKind::UpdateMid, -1, midIdx, -1, -1, 0}; }
    static SearchStep found(int idx) 
        { return {SearchStepKind::Found, idx, -1, -1, -1, 0}; }
    static SearchStep notFound() 
        { return {SearchStepKind::NotFound, -1, -1, -1, -1, 0}; }
};