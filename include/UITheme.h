#pragma once
#include <SFML/Graphics.hpp>

namespace Theme {
    // Core palette (Changed from const to mutable)
    inline sf::Color BgDark        {13, 18, 32};      
    inline sf::Color SidebarBg     {20, 27, 45};      
    inline sf::Color CardBg        {26, 35, 56};      
    inline sf::Color CardHover     {34, 46, 72};      
    inline sf::Color HeaderBg      {18, 24, 40};      
    inline sf::Color Border        {44, 58, 88};      
    inline sf::Color BorderStrong  {60, 80, 120};

    inline sf::Color TextPrimary   {230, 236, 248};
    inline sf::Color TextSecondary {150, 162, 186};
    inline sf::Color TextMuted     {104, 116, 140};

    inline sf::Color Accent        {86, 156, 255};    
    inline sf::Color AccentSoft    {86, 156, 255, 40};
    inline sf::Color Accent2       {124, 226, 178};   
    inline sf::Color Danger        {232, 100, 120};

    // Layout metrics stay const
    constexpr float SidebarWidth   = 232.f;
    constexpr float HeaderHeight   = 76.f;
    constexpr float CardPadding    = 18.f;
    constexpr float Radius         = 8.f;

    constexpr unsigned Title       = 34;
    constexpr unsigned Subtitle    = 15;
    constexpr unsigned Section     = 20;
    constexpr unsigned Body        = 14;
    constexpr unsigned Small       = 12;
    constexpr unsigned CardTitle   = 17;
}