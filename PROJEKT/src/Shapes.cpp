#include "Shapes.hpp"

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <algorithm>
#include <cmath>

static std::vector<sf::Vector2f> outline(const Shape& shape)
{
    const auto& v = shape.values;
    // Łamana, krzywa i trójkąt mają zapisane pary x, y.
    std::vector<sf::Vector2f> points;
    for (std::size_t i = 0; i + 1 < v.size(); i += 2)
        points.push_back({v[i], v[i + 1]});

    return points;
}

static void thickLine(sf::RenderTarget& target, sf::Vector2f a, sf::Vector2f b,
                      float thickness, sf::Color color)
{
    sf::Vector2f d = b - a;
    float length = d.length();
    if (length < 0.01f)
        return;

    // Gruby odcinek rysujemy jako wąski prostokąt.
    sf::Vector2f n = sf::Vector2f(-d.y, d.x) / length * (thickness / 2);
    sf::Vertex vertices[] = {{a + n, color}, {a - n, color}, {b + n, color}, {b - n, color}};
    target.draw(vertices, 4, sf::PrimitiveType::TriangleStrip);
}

void drawShape(sf::RenderTarget& target, const Shape& shape)
{
    auto points = outline(shape);
    if (points.size() < 2)
        return;

    float width = static_cast<float>(shape.thickness);
    for (std::size_t i = 1; i < points.size(); ++i)
        thickLine(target, points[i - 1], points[i], width, shape.border);

    if (shape.isClosed())
        thickLine(target, points.back(), points.front(), width, shape.border);
}
