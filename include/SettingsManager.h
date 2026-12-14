#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class SettingsManager {
public:
    static SettingsManager& getInstance();

    void load();
    void save() const;
    void resetToDefaults();
    void applyTheme();

    // Appearance
    bool darkTheme = true;
    int  accentColorIdx = 0;
    int  uiScale = 2;             // 0..4

    // Animation
    float defaultSpeed = 40.f;
    bool  autoPlay = false;
    bool  animationEffects = true;

    // Visualization
    int  defaultArraySize = 30;
    int  defaultGraphSize = 6;
    bool showStatistics = true;
    bool showComplexity = true;
    bool showPseudocode = false;   // off by default (per your earlier preference)

    // Application
    bool confirmClear = true;
    bool startMaximized = false;
    bool rememberWindow = false;

    sf::Color getAccentColor() const;
    float getScaleFactor() const;

private:
    SettingsManager() = default;
    std::string getFilePath() const;
    int  clampInt(int v, int lo, int hi) const;
    float clampFloat(float v, float lo, float hi) const;
};