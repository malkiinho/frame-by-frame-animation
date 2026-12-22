#pragma once

#include "Editor.hpp"
#include <SFML/Graphics/RenderTexture.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

class Canvas
{
public:
    void fit(sf::RenderWindow& window, float left, float top);
    void draw(sf::RenderWindow& window, const Editor& editor);

private:
    sf::RenderTexture previous{{CanvasWidth, CanvasHeight}};
};
