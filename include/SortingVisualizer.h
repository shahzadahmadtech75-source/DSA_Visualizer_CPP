#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "SortingStep.h"
#include "SortingAlgorithms.h"

class SortingVisualizer {
public:
    void setArray(const std::vector<int>& values);

    // Applies one step to the visible array and updates highlight state.
    void applyStep(const SortingStep& step);

    // Colour state that persists until changed.
    void clearHighlights();
    void markSortedRange(size_t n);      // first n indices are green
    void setComparing(int a, int b);
    void setSwapping(int a, int b);
    void setPivot(int idx);
    void setCurrent(int idx);

    void resetColours();

    // Draws the bars + value labels inside the given panel rect.
    void draw(sf::RenderTarget& target,
              const sf::FloatRect& panel,
              const sf::Font& font) const;

    const std::vector<int>& array() const { return m_values; }

private:
    std::vector<int> m_values;

    std::vector<int> m_compareIdx;
    std::vector<int> m_swapIdx;
    int m_pivot = -1;
    int m_current = -1;
    size_t m_sortedPrefix = 0;

    void drawValueLabels(sf::RenderTarget& target,
                         const sf::FloatRect& panel,
                         const sf::Font& font,
                         float barW) const;
};