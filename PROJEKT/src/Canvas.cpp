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

const sf::Texture* Canvas::background(const std::filesystem::path& path)
{
    if (path.empty())
        return nullptr;

    // Obraz wczytujemy raz, a potem korzystamy z gotowej tekstury.
    auto [it, added] = images.try_emplace(path);
    if (added && !it->second.loadFromFile(path))
        return nullptr;
    if (it->second.getSize().x == 0)
        return nullptr;

    return &it->second;
}

void Canvas::clearCache()
{
    images.clear();
}

void Canvas::drawBackground(sf::RenderTarget& target, const std::filesystem::path& path, int brightness)
{
    sf::RectangleShape paper({CanvasWidth, CanvasHeight});
    target.draw(paper);

    const sf::Texture* texture = background(path);
    if (!texture)
        return;

    sf::Sprite image(*texture);
    sf::Vector2f size(texture->getSize());
    float scale = std::min(CanvasWidth / size.x, CanvasHeight / size.y);
    image.setScale({scale, scale});
    image.setPosition({(CanvasWidth - size.x * scale) / 2, (CanvasHeight - size.y * scale) / 2});

    if (brightness < 0)
    {
        auto gray = static_cast<std::uint8_t>(255 * (100 + brightness) / 100);
        image.setColor({gray, gray, gray});
    }
    target.draw(image);

    // Dodatnia jasność to biała warstwa na zdjęciu.
    if (brightness > 0)
    {
        paper.setFillColor({255, 255, 255, static_cast<std::uint8_t>(brightness * 255 / 100)});
        target.draw(paper);
    }
}

void Canvas::draw(sf::RenderWindow& window, const Editor& editor)
{
    const auto& frames = editor.animation.frames;
    const auto& frame = frames[editor.current];
    window.clear({39, 44, 54});
    drawBackground(window, frame.background, editor.brightness);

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
