#pragma once

#include "Editor.hpp"
#include <SFML/Graphics/RenderTexture.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <map>

class Canvas
{
public:
    void fit(sf::RenderWindow& window, float left, float top);
    void draw(sf::RenderWindow& window, const Editor& editor);
    const sf::Texture* background(const std::filesystem::path& path);
    void clearCache();

private:
    sf::RenderTexture previous{{CanvasWidth, CanvasHeight}};
    std::map<std::filesystem::path, sf::Texture> images;

    void drawBackground(sf::RenderTarget& target, const std::filesystem::path& path, int brightness);
};
