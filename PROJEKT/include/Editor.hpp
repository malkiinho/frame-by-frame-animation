#pragma once

#include "Model.hpp"
#include <SFML/System/Vector2.hpp>
#include <optional>

class Editor
{
public:
    Animation animation;
    std::size_t current = 0;
    bool playing = false;

    Tool tool = Tool::None;
    float border[3] = {1, 0, 0};
    float fill[3] = {0, 1, 0};
    bool filled = false;
    int thickness = 3;

    int brightness = 0;
    bool showPrevious = true;
    int opacity = 40;

    Frame& frame();
    void goTo(std::size_t index);
    void nextFrame();
    void togglePlayback();
    void update(float seconds);

    void startDrawing(sf::Vector2f point);
    void endDrawing(sf::Vector2f point);
    void finishLine();
    void cancelDrawing();
    void undo();
    std::optional<Shape> preview(sf::Vector2f mouse) const;

private:
    float timer = 0;
    std::vector<sf::Vector2f> points;
    std::optional<sf::Vector2f> dragStart;

    Shape newShape() const;
    Shape makeLine() const;
};
