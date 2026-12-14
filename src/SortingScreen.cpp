#include "SortingScreen.h"
#include "App.h"
#include "UITheme.h"
#include <sstream>
#include <random>
#include <algorithm>
#include "SettingsManager.h"
#include <cmath>

namespace {
std::mt19937& rng() {
    static std::mt19937 g(std::random_device{}());
    return g;
}
}

SortingScreen::SortingScreen(App* app, const AssetManager* assets)
    : m_app(app) {
    m_assets = assets;
    generateRandomArray(static_cast<size_t>(m_size));
    auto& S = SettingsManager::getInstance();
m_size = S.defaultArraySize;
generateRandomArray(static_cast<size_t>(m_size));
m_speed = static_cast<int>(S.defaultSpeed);
    buildControls();
    
}

SortingScreen::~SortingScreen() = default;

void SortingScreen::buildControls() {
    // Nothing dynamic here; controls are laid out in layout().
}

void SortingScreen::onEnter() {
    if (SettingsManager::getInstance().autoPlay) {
    prepareScript();
    m_controller.play();
}
    m_infoScroll = 0.f;
    layout();
}

void SortingScreen::onResize(sf::Vector2u size) {
    m_viewport = size;
    layout();
}

void SortingScreen::layout() {
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 24.f;
    const float top = Theme::HeaderHeight + 84.f;
    const float W = static_cast<float>(m_viewport.x);
    const float H = static_cast<float>(m_viewport.y);

    m_backBtn = {{side + pad, 20.f}, {96.f, 32.f}};

    // Control panel spans the top strip below the header
    m_algoRects[0] = {{side + pad, top - 8.f}, {120.f, 30.f}};
    for (int i = 1; i < 6; ++i) {
        m_algoRects[i] = {{m_algoRects[i - 1].position.x + 126.f, top - 8.f}, {120.f, 30.f}};
    }

    // Row 2: buttons + speed
    float y2 = top + 34.f;
    m_randomBtn      = {{side + pad,          y2}, {140.f, 30.f}};
    m_playBtn        = {{side + pad + 150.f,  y2}, {80.f,  30.f}};
    m_pauseBtn       = {{side + pad + 240.f,  y2}, {80.f,  30.f}};
    m_stepBtn        = {{side + pad + 330.f,  y2}, {100.f, 30.f}};
    m_resetBtn       = {{side + pad + 440.f,  y2}, {90.f,  30.f}};
    m_speedTrack     = {{side + pad + 560.f,  y2 + 10.f},
                       {std::max(120.f, W - (side + pad + 560.f) - pad - 120.f), 10.f}};
    m_customApplyBtn = {{side + pad + 150.f, y2 + 40.f}, {100.f, 30.f}};

    // Slider thumb position
    m_speedX = (std::log10(static_cast<float>(m_speed)) - std::log10(m_speedMin))
               / (std::log10(m_speedMax) - std::log10(m_speedMin));
    m_speedX = std::clamp(m_speedX, 0.f, 1.f);

    // Visualization panel occupies the left ~68%, controls on the right
    float panelTop = y2 + 80.f;
    float availW = W - side - pad * 2.f;
    float availH = H - panelTop - pad;
    float leftW = availW * 0.66f;
    float rightW = availW - leftW - 20.f;
    // These rects are used by draw() directly; not stored here.
    (void)leftW; (void)rightW; (void)availH;
}

void SortingScreen::generateRandomArray(size_t size) {
    if (size < 1) size = 1;
    m_original.resize(size);
    std::uniform_int_distribution<int> dist(m_minValue, m_maxValue);
    for (size_t i = 0; i < size; ++i)
        m_original[i] = dist(rng());
    m_visualizer.setArray(m_original);
    m_controller.clear();
    m_lastAppliedIndex = 0;
    m_prevControllerIndex = 0;
    m_visualTime = 0.f;
}

void SortingScreen::resetArray() {
    m_visualizer.setArray(m_original);
    m_controller.clear();
    m_lastAppliedIndex = 0;
    m_prevControllerIndex = 0;
    m_visualTime = 0.f;
}

void SortingScreen::prepareScript() {
    // Build the step script from the current pristine array
    auto script = SortingAlgorithms::generate(m_original, m_algo);
    m_controller.setScript(std::move(script));
    m_controller.setSpeed(static_cast<float>(m_speed));
    m_visualizer.setArray(m_original);
    m_lastAppliedIndex = 0;
    m_prevControllerIndex = 0;
    m_visualTime = 0.f;
}

void SortingScreen::applyPendingSteps() {
    const size_t idx = m_controller.currentIndex();
    while (m_lastAppliedIndex < idx) {
        const SortingStep* step = m_controller.stepAt(m_lastAppliedIndex);
        if (!step) break;
        m_visualizer.applyStep(*step);
        // Update counters from the step kind
        switch (step->kind) {
            case StepKind::Compare: ++m_controller.stats().comparisons; break;
            case StepKind::Swap:    ++m_controller.stats().swaps;       break;
            case StepKind::Set:     ++m_controller.stats().writes;      break;
            default: break;
        }
        ++m_lastAppliedIndex;
    }
}

void SortingScreen::update(float dt, sf::Vector2f mouse) {
    (void)mouse;
    // Advance the controller if playing.
    m_controller.update(dt);
    applyPendingSteps();

    if (m_controller.isPlaying())
        m_visualTime += dt;
}

bool SortingScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse) {
    // Back
    if (const auto* mb = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mb->button == sf::Mouse::Button::Left) {
            if (m_backBtn.contains(mouse)) {
                if (m_app) m_app->navigateTo(Section::Home);
                return true;
            }
            // Algorithm selection
            for (int i = 0; i < 6; ++i) {
                if (m_algoRects[i].contains(mouse)) {
                    m_algo = static_cast<SortingAlgorithms::Algorithm>(i);
                    m_infoScroll = 0.f;
                    resetArray();
                    return true;
                }
            }
            // Playback buttons
            if (m_playBtn.contains(mouse)) {
                if (m_controller.totalSteps() == 0) prepareScript();
                if (m_controller.state() == AnimationController::State::Finished ||
                    m_controller.state() == AnimationController::State::Idle)
                    resetArray(), prepareScript();
                m_controller.play();
                return true;
            }
            if (m_pauseBtn.contains(mouse)) {
                m_controller.pause();
                return true;
            }
            if (m_stepBtn.contains(mouse)) {
                if (m_controller.totalSteps() == 0) prepareScript();
                m_controller.stepForward();
                // Force exactly one advance
                if (m_controller.state() != AnimationController::State::Finished) {
                    size_t applied = m_controller.advanceOne();
                    if (applied != static_cast<size_t>(-1)) {
                        const auto* st = m_controller.stepAt(applied);
                        if (st) m_visualizer.applyStep(*st);
                        // update counters
                        if (st) {
                            switch (st->kind) {
                                case StepKind::Compare: ++m_controller.stats().comparisons; break;
                                case StepKind::Swap:    ++m_controller.stats().swaps; break;
                                case StepKind::Set:     ++m_controller.stats().writes; break;
                                default: break;
                            }
                        }
                        ++m_lastAppliedIndex;
                    }
                }
                return true;
            }
            if (m_resetBtn.contains(mouse)) {
                resetArray();
                return true;
            }
            if (m_randomBtn.contains(mouse)) {
                generateRandomArray(static_cast<size_t>(m_size));
                return true;
            }
            // Speed track
            if (m_speedTrack.contains(mouse)) {
                float t = (mouse.x - m_speedTrack.position.x) / m_speedTrack.size.x;
                t = std::clamp(t, 0.f, 1.f);
                m_speedX = t;
                float logMin = std::log10(m_speedMin);
                float logMax = std::log10(m_speedMax);
                m_speed = static_cast<int>(std::pow(10.f, logMin + t * (logMax - logMin)));
                m_controller.setSpeed(static_cast<float>(m_speed));
                return true;
            }
        }
    }

    if (const auto* mw = event.getIf<sf::Event::MouseWheelScrolled>()) {
        if (mw->wheel == sf::Mouse::Wheel::Vertical) {
            if (m_infoRect.contains(mouse)) {
                m_infoScroll -= mw->delta * 40.f;
                // Clamp against the last-known content height; final clamp
                // is also applied at draw time when content height is fresh.
                float maxScroll = std::max(0.f, m_infoContentH - m_infoRect.size.y + 24.f);
                m_infoScroll = std::clamp(m_infoScroll, 0.f, maxScroll);
                return true;
            }
        }
    }


        if (const auto* mw = event.getIf<sf::Event::MouseWheelScrolled>()) {
        if (mw->wheel == sf::Mouse::Wheel::Vertical) {
            if (m_infoRect.contains(mouse)) {
                m_infoScroll -= mw->delta * 40.f;
                float maxScroll = std::max(0.f, m_infoContentH - m_infoRect.size.y + 24.f);
                m_infoScroll = std::clamp(m_infoScroll, 0.f, maxScroll);
                return true;
            }
        }
    }
    if (const auto* kp = event.getIf<sf::Event::KeyPressed>()) {
        if (kp->code == sf::Keyboard::Key::Escape) {
            if (m_app) m_app->navigateTo(Section::Home);
            return true;
        }
        if (kp->code == sf::Keyboard::Key::Space) {
            if (m_controller.isPlaying()) m_controller.pause();
            else {
                if (m_controller.totalSteps() == 0) prepareScript();
                m_controller.play();
            }
            return true;
        }
        if (kp->code == sf::Keyboard::Key::Right) {
            if (m_controller.totalSteps() == 0) prepareScript();
            size_t applied = m_controller.advanceOne();
            if (applied != static_cast<size_t>(-1)) {
                const auto* st = m_controller.stepAt(applied);
                if (st) {
                    m_visualizer.applyStep(*st);
                    switch (st->kind) {
                        case StepKind::Compare: ++m_controller.stats().comparisons; break;
                        case StepKind::Swap:    ++m_controller.stats().swaps; break;
                        case StepKind::Set:     ++m_controller.stats().writes; break;
                        default: break;
                    }
                }
                ++m_lastAppliedIndex;
            }
            return true;
        }
    }
    return false;
}

void SortingScreen::drawHeader(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;

    sf::RectangleShape header({static_cast<float>(m_viewport.x) - side, Theme::HeaderHeight});
    header.setPosition({side, 0.f});
    header.setFillColor(Theme::HeaderBg);
    target.draw(header);

    sf::RectangleShape line({static_cast<float>(m_viewport.x) - side, 1.f});
    line.setPosition({side, Theme::HeaderHeight - 1.f});
    line.setFillColor(Theme::Border);
    target.draw(line);

    sf::Text title(f, "Sorting Visualizer", Theme::Section);
    title.setFillColor(Theme::TextPrimary);
    title.setStyle(sf::Text::Bold);
    title.setPosition({side + 28.f, 24.f});
    target.draw(title);

    sf::Text sub(f, "Bubble · Selection · Insertion · Merge · Quick · Heap",
                 Theme::Small);
    sub.setFillColor(Theme::TextSecondary);
    sub.setPosition({side + 28.f, 48.f});
    target.draw(sub);

    // Back button
    sf::RectangleShape backBg({m_backBtn.size.x, m_backBtn.size.y});
    backBg.setPosition(m_backBtn.position);
    backBg.setFillColor(m_backHovered ? Theme::CardHover : Theme::CardBg);
    backBg.setOutlineColor(Theme::Border);
    backBg.setOutlineThickness(1.f);
    target.draw(backBg);

    sf::Text backTxt(f, "< Back", Theme::Small);
    backTxt.setFillColor(m_backHovered ? Theme::Accent : Theme::TextSecondary);
    auto b = backTxt.getLocalBounds();
    backTxt.setPosition({
        m_backBtn.position.x + (m_backBtn.size.x - b.size.x) * 0.5f - b.position.x,
        m_backBtn.position.y + (m_backBtn.size.y - b.size.y) * 0.5f - b.position.y
    });
    target.draw(backTxt);
}

void SortingScreen::drawAlgoSelector(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();
    for (int i = 0; i < 6; ++i) {
        bool active = (static_cast<int>(m_algo) == i);
        auto& r = m_algoRects[i];
        sf::RectangleShape bg({r.size.x, r.size.y});
        bg.setPosition(r.position);
        bg.setFillColor(active ? Theme::AccentSoft : Theme::CardBg);
        bg.setOutlineColor(active ? Theme::Accent : Theme::Border);
        bg.setOutlineThickness(1.f);
        target.draw(bg);

        sf::Text t(f, SortingAlgorithms::info(
            static_cast<SortingAlgorithms::Algorithm>(i)).name, Theme::Small);
        t.setFillColor(active ? Theme::Accent : Theme::TextSecondary);
        auto b = t.getLocalBounds();
        t.setPosition({
            r.position.x + (r.size.x - b.size.x) * 0.5f - b.position.x,
            r.position.y + (r.size.y - b.size.y) * 0.5f - b.position.y
        });
        target.draw(t);
    }
}

void SortingScreen::drawSpeedSlider(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();

    sf::RectangleShape track({m_speedTrack.size.x, 6.f});
    track.setPosition({m_speedTrack.position.x,
                       m_speedTrack.position.y + 2.f});
    track.setFillColor(Theme::Border);
    target.draw(track);

    float tx = m_speedTrack.position.x + m_speedX * m_speedTrack.size.x;
    sf::CircleShape thumb(8.f);
    thumb.setOrigin({8.f, 8.f});
    thumb.setPosition({tx, m_speedTrack.position.y + 5.f});
    thumb.setFillColor(Theme::Accent);
    target.draw(thumb);

    sf::Text lbl(f, "Speed: " + std::to_string(m_speed) + " steps/s", Theme::Small);
    lbl.setFillColor(Theme::TextMuted);
    lbl.setPosition({m_speedTrack.position.x, m_speedTrack.position.y - 20.f});
    target.draw(lbl);
}

void SortingScreen::drawControlPanel(sf::RenderTarget& target) const {
    drawAlgoSelector(target);
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();

    auto drawBtn = [&](const sf::FloatRect& r, const char* label,
                       bool highlighted = false) {
        sf::RectangleShape bg({r.size.x, r.size.y});
        bg.setPosition(r.position);
        bg.setFillColor(highlighted ? Theme::Accent : Theme::CardBg);
        bg.setOutlineColor(highlighted ? Theme::Accent : Theme::Border);
        bg.setOutlineThickness(1.f);
        target.draw(bg);
        sf::Text t(f, label, Theme::Small);
        t.setFillColor(highlighted ? sf::Color::White : Theme::TextPrimary);
        auto b = t.getLocalBounds();
        t.setPosition({
            r.position.x + (r.size.x - b.size.x) * 0.5f - b.position.x,
            r.position.y + (r.size.y - b.size.y) * 0.5f - b.position.y
        });
        target.draw(t);
    };

    bool playing = m_controller.isPlaying();
    bool finished = m_controller.isFinished();

    drawBtn(m_randomBtn, "Randomize");
    drawBtn(m_playBtn,  playing ? "Playing" : "Play",  playing);
    drawBtn(m_pauseBtn, "Pause");
    drawBtn(m_stepBtn,  "Step >");
    drawBtn(m_resetBtn, finished ? "Restart" : "Reset");
    drawSpeedSlider(target);
}

void SortingScreen::drawStatsPanel(sf::RenderTarget& target) const {
    if (!m_assets) return;
    if (!SettingsManager::getInstance().showStatistics) return;
    if (!SettingsManager::getInstance().showComplexity) return;
    const sf::Font& f = m_assets->font();
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 24.f;
    const float W = static_cast<float>(m_viewport.x);
    const float H = static_cast<float>(m_viewport.y);
    const float panelTop = Theme::HeaderHeight + 84.f + 34.f + 80.f;
    const float availW = W - side - pad * 2.f;
    const float availH = H - panelTop - pad;
    const float leftW = availW * 0.66f;

    // Right column: stats over info
    sf::FloatRect statsRect{{side + pad + leftW + 20.f, panelTop},
                            {availW - leftW - 20.f, availH * 0.38f}};
    sf::RectangleShape bg({statsRect.size.x, statsRect.size.y});
    bg.setPosition(statsRect.position);
    bg.setFillColor(Theme::CardBg);
    bg.setOutlineColor(Theme::Border);
    bg.setOutlineThickness(1.f);
    target.draw(bg);

    auto& s = m_controller.stats();
    float x = statsRect.position.x + 16.f;
    float y = statsRect.position.y + 14.f;

    sf::Text h(f, "Statistics", Theme::Body);
    h.setFillColor(Theme::TextMuted);
    h.setPosition({x, y});
    target.draw(h);
    y += 26.f;

    auto row = [&](const std::string& k, const std::string& v) {
        sf::Text kt(f, k, Theme::Small);
        kt.setFillColor(Theme::TextSecondary);
        kt.setPosition({x, y});
        target.draw(kt);
        sf::Text vt(f, v, Theme::Small);
        vt.setFillColor(Theme::TextPrimary);
        vt.setPosition({statsRect.position.x + statsRect.size.x - 16.f
                        - vt.getLocalBounds().size.x, y});
        target.draw(vt);
        y += 20.f;
    };

    row("Comparisons:", std::to_string(s.comparisons));
    row("Swaps:",       std::to_string(s.swaps));
    row("Writes:",      std::to_string(s.writes));
    row("Steps:",
        std::to_string(s.stepsDone) + " / " + std::to_string(s.stepsTotal));
    row("Elapsed:",     std::to_string(m_visualTime).substr(0, 5) + " s");
}

void SortingScreen::drawInfoPanel(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 24.f;
    const float W = static_cast<float>(m_viewport.x);
    const float H = static_cast<float>(m_viewport.y);
    const float panelTop = Theme::HeaderHeight + 84.f + 34.f + 80.f;
    const float availW = W - side - pad * 2.f;
    const float availH = H - panelTop - pad;
    const float leftW = availW * 0.66f;

    m_infoRect = sf::FloatRect{
        {side + pad + leftW + 20.f, panelTop + availH * 0.38f + 12.f},
        {availW - leftW - 20.f, availH * 0.62f - 12.f}};

    // Background + border
    sf::RectangleShape bg({m_infoRect.size.x, m_infoRect.size.y});
    bg.setPosition(m_infoRect.position);
    bg.setFillColor(Theme::CardBg);
    bg.setOutlineColor(Theme::Border);
    bg.setOutlineThickness(1.f);
    target.draw(bg);

    auto& info = SortingAlgorithms::info(m_algo);
    const float innerX = m_infoRect.position.x + 16.f;
    const float innerY = m_infoRect.position.y + 14.f;
    const float maxW   = m_infoRect.size.x - 32.f;

    // Virtual y cursor. We start at innerY - m_infoScroll so the scroll
    // offset shifts all content up. Then we clamp drawing to the visible
    // band [innerY, innerY + visibleH] and skip anything outside.
    const float visibleTop    = m_infoRect.position.y + 4.f;
    const float visibleBottom = m_infoRect.position.y + m_infoRect.size.y - 4.f;

    float y = innerY - m_infoScroll;

    // Helper: only draw a text object if any part of its bounding box
    // intersects the visible band.
    auto tryDraw = [&](const sf::Text& t, float lineY) {
        const float lineH = 20.f;
        if (lineY + lineH < visibleTop)    return;
        if (lineY > visibleBottom)         return;
        target.draw(t);
    };

    // Title
    {
        sf::Text title(f, info.name, Theme::Body);
        title.setFillColor(Theme::TextPrimary);
        title.setStyle(sf::Text::Bold);
        title.setPosition({innerX, y});
        tryDraw(title, y);
        y += 24.f;
    }

    // Wrapped explanation
    {
        std::istringstream iss(info.explanation);
        std::string word, line;
        while (iss >> word) {
            std::string test = line.empty() ? word : line + " " + word;
            sf::Text probe(f, test, Theme::Small);
            if (probe.getLocalBounds().size.x > maxW && !line.empty()) {
                sf::Text t(f, line, Theme::Small);
                t.setFillColor(Theme::TextSecondary);
                t.setPosition({innerX, y});
                tryDraw(t, y);
                y += 18.f;
                line = word;
            } else {
                line = test;
            }
        }
        if (!line.empty()) {
            sf::Text t(f, line, Theme::Small);
            t.setFillColor(Theme::TextSecondary);
            t.setPosition({innerX, y});
            tryDraw(t, y);
            y += 18.f;
        }
    }
    y += 6.f;

    // Complexity rows
    auto complexRow = [&](const char* k, const char* v) {
        sf::Text kt(f, k, Theme::Small);
        kt.setFillColor(Theme::TextMuted);
        kt.setPosition({innerX, y});
        tryDraw(kt, y);

        sf::Text vt(f, v, Theme::Small);
        vt.setFillColor(Theme::TextPrimary);
        vt.setPosition({innerX + 130.f, y});
        tryDraw(vt, y);

        y += 18.f;
    };
    complexRow("Best:",      info.best);
    complexRow("Average:",   info.average);
    complexRow("Worst:",     info.worst);
    complexRow("Space:",     info.space);
    complexRow("Stability:", info.stability);

    y += 6.f;
    
    // Record content height so the scroll clamp in handleEvent knows
    // how far the user can scroll.
        // y has been advanced past all content regardless of clipping.
    // Convert back to content-space height (accounting for the scroll shift).
    m_infoContentH = (y + m_infoScroll) - innerY + 24.f;

    // Scrollbar
    float maxScroll = std::max(0.f, m_infoContentH - m_infoRect.size.y + 24.f);
    if (m_infoContentH > m_infoRect.size.y) {
        const float trackX = m_infoRect.position.x + m_infoRect.size.x - 8.f;
        const float trackY = m_infoRect.position.y + 8.f;
        const float trackH = m_infoRect.size.y - 16.f;

        sf::RectangleShape track({4.f, trackH});
        track.setPosition({trackX, trackY});
        track.setFillColor(sf::Color(40, 50, 70));
        target.draw(track);

        float ratio = std::clamp(m_infoRect.size.y / m_infoContentH, 0.05f, 1.f);
        float thumbH = trackH * ratio;
        float scrollRatio = (maxScroll > 0.f) ? (m_infoScroll / maxScroll) : 0.f;
        float thumbY = trackY + (trackH - thumbH) * scrollRatio;

        sf::RectangleShape thumb({4.f, thumbH});
        thumb.setPosition({trackX, thumbY});
        thumb.setFillColor(Theme::Accent);
        target.draw(thumb);
    }
}
void SortingScreen::draw(sf::RenderTarget& target) const {
    drawHeader(target);
    drawControlPanel(target);

    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 24.f;
    const float W = static_cast<float>(m_viewport.x);
    const float H = static_cast<float>(m_viewport.y);
    const float panelTop = Theme::HeaderHeight + 84.f + 34.f + 80.f;
    const float availW = W - side - pad * 2.f;
    const float availH = H - panelTop - pad;
    const float leftW = availW * 0.66f;

    sf::FloatRect vizRect{{side + pad, panelTop}, {leftW, availH}};
    if (m_assets) m_visualizer.draw(target, vizRect, m_assets->font());

    drawStatsPanel(target);
    drawInfoPanel(target);

    // Completion overlay
    if (m_controller.isFinished() && m_assets) {
        const sf::Font& f = m_assets->font();
        sf::RectangleShape overlay({vizRect.size.x, 40.f});
        overlay.setPosition({vizRect.position.x,
                             vizRect.position.y + vizRect.size.y - 48.f});
        overlay.setFillColor(sf::Color(0, 0, 0, 160));
        target.draw(overlay);
        sf::Text done(f, "Sorting complete!", Theme::Body);
        done.setFillColor(sf::Color(120, 220, 160));
        auto b = done.getLocalBounds();
        done.setPosition({
            vizRect.position.x + (vizRect.size.x - b.size.x) * 0.5f,
            vizRect.position.y + vizRect.size.y - 40.f
        });
        target.draw(done);
    }
}