#include "AnimationController.h"

void AnimationController::setScript(std::vector<SortingStep> script) {
    m_script = std::move(script);
    m_index = 0;
    m_accum = 0.f;
    m_state = State::Idle;
    m_stats.reset();
    m_stats.stepsTotal = static_cast<long long>(m_script.size());
}

void AnimationController::clear() {
    m_script.clear();
    m_index = 0;
    m_accum = 0.f;
    m_state = State::Idle;
    m_stats.reset();
}

void AnimationController::play() {
    if (!m_script.empty() && m_state != State::Finished)
        m_state = State::Playing;
}

void AnimationController::pause() {
    if (m_state == State::Playing) m_state = State::Paused;
}

void AnimationController::resume() {
    if (m_state == State::Paused) m_state = State::Playing;
}

void AnimationController::reset() {
    m_index = 0;
    m_accum = 0.f;
    m_state = State::Idle;
    m_stats.reset();
    m_stats.stepsTotal = static_cast<long long>(m_script.size());
}

void AnimationController::stepForward() {
    if (m_state == State::Playing) m_state = State::Paused;
    if (m_state == State::Idle)    m_state = State::Paused;
    m_accum = 0.f;
}

const SortingStep* AnimationController::stepAt(size_t i) const {
    if (i >= m_script.size()) return nullptr;
    return &m_script[i];
}

const SortingStep* AnimationController::peekCurrent() const {
    return stepAt(m_index);
}

size_t AnimationController::advanceOne() {
    if (m_index >= m_script.size()) return static_cast<size_t>(-1);
    size_t applied = m_index;
    ++m_index;
    ++m_stats.stepsDone;
    if (m_index >= m_script.size()) m_state = State::Finished;
    return applied;
}

void AnimationController::update(float dt) {
    if (m_state != State::Playing) return;
    if (m_index >= m_script.size()) { m_state = State::Finished; return; }

    m_accum += dt;
    const float interval = 1.f / (m_stepsPerSecond <= 0.f ? 1.f : m_stepsPerSecond);

    int guard = 0;
    while (m_accum >= interval && m_index < m_script.size() && guard < 8) {
        m_accum -= interval;
        advanceOne();
        ++guard;
    }
}