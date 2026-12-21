#pragma once

#include "Model.hpp"
#include <SFML/System/Vector2.hpp>
#include <optional>

class Editor
{
public:
    Animation animation;
    std::size_t current = 0;

    Tool tool = Tool::None;
    float border[3] = {1, 0, 0};
    int thickness = 3;

    Frame& frame();

    void startDrawing(sf::Vector2f point);
    void finishLine();
    void cancelDrawing();

private:
    std::vector<sf::Vector2f> points;

    Shape newShape() const;
    Shape makeLine() const;
};
