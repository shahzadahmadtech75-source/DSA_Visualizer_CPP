#include "SortingVisualizer.h"
#include "UITheme.h"
#include <algorithm>

void SortingVisualizer::setArray(const std::vector<int>& values) {
    m_values = values;
    resetColours();
}

void SortingVisualizer::resetColours() {
    m_compareIdx.clear();
    m_swapIdx.clear();
    m_pivot = -1;
    m_current = -1;
    m_sortedPrefix = 0;
}

void SortingVisualizer::clearHighlights() {
    m_compareIdx.clear();
    m_swapIdx.clear();
    m_pivot = -1;
    m_current = -1;
}

void SortingVisualizer::markSortedRange(size_t n) { m_sortedPrefix = n; }
void SortingVisualizer::setComparing(int a, int b) {
    m_compareIdx.clear();
    if (a >= 0) m_compareIdx.push_back(a);
    if (b >= 0) m_compareIdx.push_back(b);
}
void SortingVisualizer::setSwapping(int a, int b) {
    m_swapIdx.clear();
    if (a >= 0) m_swapIdx.push_back(a);
    if (b >= 0) m_swapIdx.push_back(b);
}
void SortingVisualizer::setPivot(int idx)   { m_pivot = idx; }
void SortingVisualizer::setCurrent(int idx) { m_current = idx; }

void SortingVisualizer::applyStep(const SortingStep& s) {
    switch (s.kind) {
        case StepKind::Compare:
            setComparing(s.a, s.b);
            break;
        case StepKind::Swap:
            if (s.a >= 0 && s.b >= 0 &&
                s.a < static_cast<int>(m_values.size()) &&
                s.b < static_cast<int>(m_values.size())) {
                std::swap(m_values[s.a], m_values[s.b]);
            }
            setSwapping(s.a, s.b);
            break;
        case StepKind::Set:
            if (s.a >= 0 && s.a < static_cast<int>(m_values.size()))
                m_values[s.a] = s.value;
            setCurrent(s.a);
            break;
        case StepKind::MarkSorted:
            if (s.a + 1 > static_cast<int>(m_sortedPrefix))
                m_sortedPrefix = static_cast<size_t>(s.a + 1);
            break;
        case StepKind::MarkPivot:
            setPivot(s.a);
            break;
    }
}

void SortingVisualizer::draw(sf::RenderTarget& target,
                             const sf::FloatRect& panel,
                             const sf::Font& font) const {
    // Panel background
    sf::RectangleShape bg({panel.size.x, panel.size.y});
    bg.setPosition(panel.position);
    bg.setFillColor(Theme::CardBg);
    bg.setOutlineColor(Theme::Border);
    bg.setOutlineThickness(1.f);
    target.draw(bg);

    if (m_values.empty()) {
        sf::Text empty(font, "Array is empty", Theme::Body);
        empty.setFillColor(Theme::TextMuted);
        auto b = empty.getLocalBounds();
        empty.setPosition({panel.position.x + (panel.size.x - b.size.x) * 0.5f,
                           panel.position.y + panel.size.y * 0.5f - b.size.y});
        target.draw(empty);
        return;
    }

    const float padX = 16.f;
    const float padTop = 40.f;
    const float padBottom = 24.f;
    const float areaW = panel.size.x - padX * 2.f;
    const float areaH = panel.size.y - padTop - padBottom;
    const float baseY = panel.position.y + padTop + areaH;

    const size_t n = m_values.size();
    const float slotW = areaW / static_cast<float>(n);
    float barW = slotW * 0.8f;
    if (barW < 2.f) barW = 2.f;
    if (barW > 48.f) barW = 48.f;

    int maxVal = 1;
    for (int v : m_values) if (v > maxVal) maxVal = v;

    // Highlight lookups
    auto isCompare = [&](int idx) {
        for (int i : m_compareIdx) if (i == idx) return true;
        return false;
    };
    auto isSwap = [&](int idx) {
        for (int i : m_swapIdx) if (i == idx) return true;
        return false;
    };

    for (size_t i = 0; i < n; ++i) {
        float h = areaH * (static_cast<float>(m_values[i]) / static_cast<float>(maxVal));
        if (h < 2.f) h = 2.f;
        float x = panel.position.x + padX + static_cast<float>(i) * slotW
                  + (slotW - barW) * 0.5f;
        float y = baseY - h;

        sf::Color c = Theme::Accent;
        if (isSwap(static_cast<int>(i)))         c = sf::Color(255, 120,  90);   // red/orange
        else if (static_cast<int>(i) == m_pivot) c = sf::Color(190, 140, 255);   // purple
        else if (isCompare(static_cast<int>(i))) c = sf::Color(255, 210,  90);   // yellow
        else if (static_cast<int>(i) == m_current) c = sf::Color(160, 220, 255); // light blue
        else if (i < m_sortedPrefix)             c = sf::Color(120, 220, 160);   // green

        sf::RectangleShape bar({barW, h});
        bar.setPosition({x, y});
        bar.setFillColor(c);
        target.draw(bar);
    }

    drawValueLabels(target, panel, font, barW);
}

void SortingVisualizer::drawValueLabels(sf::RenderTarget& target,
                                        const sf::FloatRect& panel,
                                        const sf::Font& font,
                                        float barW) const {
    const size_t n = m_values.size();
    if (n == 0) return;
    // Don't draw labels if bars are too thin
    if (barW < 8.f) return;

    const float padX = 16.f;
    const float padTop = 40.f;
    const float padBottom = 24.f;
    const float areaW = panel.size.x - padX * 2.f;
    const float areaH = panel.size.y - padTop - padBottom;
    const float baseY = panel.position.y + padTop + areaH;
    const float slotW = areaW / static_cast<float>(n);

    int maxVal = 1;
    for (int v : m_values) if (v > maxVal) maxVal = v;

        for (size_t i = 0; i < n; ++i) {
        float h = areaH * (static_cast<float>(m_values[i]) / static_cast<float>(maxVal));
        if (h < 2.f) h = 2.f;
        float x = panel.position.x + padX + static_cast<float>(i) * slotW;
        float y = baseY - h - 18.f;

        unsigned fontSize = (barW >= 14.f) ? 12 : 9;
        sf::Text label(font, std::to_string(m_values[i]), fontSize);
        label.setFillColor(Theme::TextPrimary);
        auto b = label.getLocalBounds();
        label.setPosition({x + (slotW - b.size.x) * 0.5f - b.position.x, y});
        target.draw(label);
    }
}