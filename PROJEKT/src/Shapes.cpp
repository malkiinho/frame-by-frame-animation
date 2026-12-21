#include "Shapes.hpp"

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <algorithm>
#include <cmath>

static std::vector<sf::Vector2f> curvePoints(const std::vector<sf::Vector2f>& points)
{
    std::vector<sf::Vector2f> curve;
    // Krzywa Catmulla-Roma przechodzi przez wszystkie kliknięte punkty.
    for (std::size_t i = 0; i + 1 < points.size(); ++i)
    {
        auto p0 = points[i == 0 ? 0 : i - 1];
        auto p1 = points[i];
        auto p2 = points[i + 1];
        auto p3 = points[std::min(i + 2, points.size() - 1)];

        for (int k = 0; k < 16; ++k)
        {
            float t = k / 16.f;
            float t2 = t * t;
            float t3 = t2 * t;
            curve.push_back(0.5f * (2.f * p1 + (p2 - p0) * t
                + (2.f * p0 - 5.f * p1 + 4.f * p2 - p3) * t2
                + (3.f * p1 - p0 - 3.f * p2 + p3) * t3));
        }
    }
    if (!points.empty())
        curve.push_back(points.back());
    return curve;
}

static std::vector<sf::Vector2f> outline(const Shape& shape)
{
    const auto& v = shape.values;
    // Łamana, krzywa i trójkąt mają zapisane pary x, y.
    std::vector<sf::Vector2f> points;
    for (std::size_t i = 0; i + 1 < v.size(); i += 2)
        points.push_back({v[i], v[i + 1]});

    if (shape.type == 's')
        return curvePoints(points);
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
