#pragma once
#include <SFML/Graphics.hpp>

class cScreen
{
public:
    cScreen();
    virtual ~cScreen() = default;
    
    // Pure virtual - all derived classes must implement
    virtual int Run(sf::RenderWindow& window) = 0;
};


