#pragma once
#include <SFML/Graphics.hpp>

namespace Theme {
    // Core palette — dark navy educational UI
    inline const sf::Color BgDark        {13, 18, 32};      // window background
    inline const sf::Color SidebarBg     {20, 27, 45};      // sidebar
    inline const sf::Color CardBg        {26, 35, 56};      // cards
    inline const sf::Color CardHover     {34, 46, 72};      // card hover
    inline const sf::Color HeaderBg      {18, 24, 40};      // header strip
    inline const sf::Color Border        {44, 58, 88};      // subtle borders
    inline const sf::Color BorderStrong  {60, 80, 120};

    inline const sf::Color TextPrimary   {230, 236, 248};
    inline const sf::Color TextSecondary {150, 162, 186};
    inline const sf::Color TextMuted     {104, 116, 140};

    inline const sf::Color Accent        {86, 156, 255};    // primary accent (blue)
    inline const sf::Color AccentSoft    {86, 156, 255, 40};
    inline const sf::Color Accent2       {124, 226, 178};   // teal for tags
    inline const sf::Color Danger        {232, 100, 120};

    // Layout metrics
    constexpr float SidebarWidth   = 232.f;
    constexpr float HeaderHeight   = 76.f;
    constexpr float CardPadding    = 18.f;
    constexpr float Radius         = 8.f;

    // Typography sizes
    constexpr unsigned Title       = 34;
    constexpr unsigned Subtitle    = 15;
    constexpr unsigned Section     = 20;
    constexpr unsigned Body        = 14;
    constexpr unsigned Small       = 12;
    constexpr unsigned CardTitle   = 17;
}