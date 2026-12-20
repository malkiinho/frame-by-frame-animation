#pragma once

#include <SFML/Graphics/Color.hpp>
#include <filesystem>
#include <vector>

constexpr unsigned CanvasWidth = 1800;
constexpr unsigned CanvasHeight = 900;

enum class Tool { None, Polyline, Curve, Circle, Ellipse, Square, Triangle };

struct Shape
{
    // Litery są takie same jak w pliku animacji.
    char type = 'l';
    std::vector<float> values;
    sf::Color border = sf::Color::White;
    sf::Color fill = sf::Color::White;
    bool filled = false;
    int thickness = 1;

    bool isClosed() const
    {
        return type == 'o' || type == 'e' || type == 'q' || type == 'p';
    }
};

struct Frame
{
    std::filesystem::path background;
    std::vector<Shape> shapes;
};

struct Animation
{
    std::vector<Frame> frames{Frame{}};
    int fps = 12;
};
