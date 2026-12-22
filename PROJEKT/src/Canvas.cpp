#include "Canvas.hpp"
#include "Shapes.hpp"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Window/Mouse.hpp>
#include <algorithm>
#include <cstdint>

void Canvas::fit(sf::RenderWindow& window, float left, float top)
{
    // Płótno zawsze ma 1800 na 900. Zmieniamy tylko jego rozmiar na ekranie.
    sf::Vector2f size(window.getSize());
    if (size.x <= left || size.y <= top)
        return;

    float scale = std::min((size.x - left - 32) / CanvasWidth, (size.y - top - 32) / CanvasHeight);
    float width = CanvasWidth * scale;
    float height = CanvasHeight * scale;
    float x = left + (size.x - left - width) / 2;
    float y = top + (size.y - top - height) / 2;

    sf::View view(sf::FloatRect({0, 0}, {CanvasWidth, CanvasHeight}));
    view.setViewport({{x / size.x, y / size.y}, {width / size.x, height / size.y}});
    window.setView(view);
}

void Canvas::draw(sf::RenderWindow& window, const Editor& editor)
{
    const auto& frames = editor.animation.frames;
    const auto& frame = frames[editor.current];
    window.clear({39, 44, 54});
    sf::RectangleShape paper({CanvasWidth, CanvasHeight});
    window.draw(paper);

    if (!editor.playing && editor.showPrevious && editor.current > 0)
    {
        // Najpierw rysujemy całą poprzednią klatkę, potem zmieniamy jej przezroczystość.
        previous.clear(sf::Color::Transparent);
        for (const Shape& shape : frames[editor.current - 1].shapes)
            drawShape(previous, shape);
        previous.display();

        sf::Sprite layer(previous.getTexture());
        layer.setColor({255, 255, 255, static_cast<std::uint8_t>(editor.opacity * 255 / 100)});
        window.draw(layer);
    }

    for (const Shape& shape : frame.shapes)
        drawShape(window, shape);

    auto mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    if (auto shape = editor.preview(mouse))
        drawShape(window, *shape);
}
