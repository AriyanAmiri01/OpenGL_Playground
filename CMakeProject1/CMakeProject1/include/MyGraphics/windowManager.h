#pragma once

#include "ArHeaders.h"

class windowManager {
public:
    windowManager();
    const sf::Window& GetWindow() const;
    sf::Window& GetWindow();
private:
    unique_ptr<sf::Window> window;
};
