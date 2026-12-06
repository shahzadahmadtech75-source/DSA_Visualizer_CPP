#pragma once
#include <vector>
#include <cstddef>
#include "SortingStep.h"
#include "SortingStatistics.h"

class AnimationController {
public:
    enum class State { Idle, Playing, Paused, Finished };

    void setScript(std::vector<SortingStep> script);
    void clear();

    void play();
    void pause();
    void resume();
    void stepForward();
    void reset();

    void update(float dt);

    State state() const { return m_state; }
    bool isPlaying()  const { return m_state == State::Playing; }
    bool isFinished() const { return m_state == State::Finished; }

    float speed() const { return m_stepsPerSecond; }
    void  setSpeed(float stepsPerSecond) { m_stepsPerSecond = stepsPerSecond; }

    size_t currentIndex() const { return m_index; }
    size_t totalSteps()   const { return m_script.size(); }

    const SortingStep* stepAt(size_t i) const;
    const SortingStep* peekCurrent() const;

    size_t advanceOne();

    SortingStatistics& stats() { return m_stats; }
    const SortingStatistics& stats() const { return m_stats; }

private:
    std::vector<SortingStep> m_script;
    size_t m_index = 0;
    float  m_accum = 0.f;
    float  m_stepsPerSecond = 40.f;
    State  m_state = State::Idle;
    SortingStatistics m_stats;
};