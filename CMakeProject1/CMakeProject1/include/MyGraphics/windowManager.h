#pragma once

#include "ArHeaders.h"

class WindowManager {
public:
    WindowManager();
    const sf::Window& GetWindow() const;
    sf::Window& GetWindow();
private:
    unique_ptr<sf::Window> window;
};
