#include "Shapes.hpp"

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <algorithm>
#include <cmath>

std::optional<Shape> makeDrag(Tool tool, sf::Vector2f start, sf::Vector2f end, Shape shape)
{
    float dx = end.x - start.x;
    float dy = end.y - start.y;

    switch (tool)
    {
        case Tool::Circle:
        {
            // Pierwsze kliknięcie wyznacza środek okręgu.
            float radius = std::round(std::hypot(dx, dy));
            if (radius < 1)
                return std::nullopt;

            shape.type = 'o';
            shape.values = {std::round(start.x), std::round(start.y), radius};
            break;
        }
        case Tool::Ellipse:
        {
            float rx = std::round(std::abs(dx) / 2);
            float ry = std::round(std::abs(dy) / 2);
            if (rx < 1 || ry < 1)
                return std::nullopt;

            shape.type = 'e';
            shape.values = {std::round((start.x + end.x) / 2), std::round((start.y + end.y) / 2), rx, ry};
            break;
        }
        case Tool::Square:
        {
            float side = std::round(std::max(std::abs(dx), std::abs(dy)));
            if (side < 1)
                return std::nullopt;

            // Kwadrat można też ciągnąć w lewo i w górę.
            float x = dx >= 0 ? start.x : start.x - side;
            float y = dy >= 0 ? start.y : start.y - side;
            shape.type = 'q';
            shape.values = {std::round(x), std::round(y), side};
            break;
        }
        case Tool::Triangle:
        {
            float x0 = std::round(start.x), y0 = std::round(start.y);
            float x1 = std::round(end.x), y1 = std::round(end.y);
            if (x0 == x1 || y0 == y1)
                return std::nullopt;

            shape.type = 'p';
            shape.values = {std::round((x0 + x1) / 2), y0, x0, y1, x1, y1};
            break;
        }
        default:
            return std::nullopt;
    }
    return shape;
}

static std::vector<sf::Vector2f> ellipsePoints(float x, float y, float rx, float ry)
{
    // Większa elipsa potrzebuje więcej punktów, żeby była gładka.
    int count = std::clamp(static_cast<int>(std::max(rx, ry) / 2) + 24, 24, 200);
    std::vector<sf::Vector2f> points;
    for (int i = 0; i < count; ++i)
    {
        float angle = 6.2831853f * i / count;
        points.push_back({x + rx * std::cos(angle), y + ry * std::sin(angle)});
    }
    return points;
}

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
    if (shape.type == 'o')
        return ellipsePoints(v[0], v[1], v[2], v[2]);
    if (shape.type == 'e')
        return ellipsePoints(v[0], v[1], v[2], v[3]);
    if (shape.type == 'q')
        return {{v[0], v[1]}, {v[0] + v[2], v[1]}, {v[0] + v[2], v[1] + v[2]}, {v[0], v[1] + v[2]}};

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

    if (shape.isClosed() && shape.filled)
    {
        sf::VertexArray fill(sf::PrimitiveType::TriangleFan);
        for (auto point : points)
            fill.append({point, shape.fill});
        target.draw(fill);
    }

    float width = static_cast<float>(shape.thickness);
    for (std::size_t i = 1; i < points.size(); ++i)
        thickLine(target, points[i - 1], points[i], width, shape.border);

    if (shape.isClosed())
        thickLine(target, points.back(), points.front(), width, shape.border);

    // Kółka zakrywają przerwy w rogach grubych linii.
    if (width >= 3 && (shape.type == 'l' || shape.type == 'q' || shape.type == 'p'))
    {
        sf::CircleShape corner(width / 2, 16);
        corner.setOrigin({width / 2, width / 2});
        corner.setFillColor(shape.border);
        for (auto point : points)
        {
            corner.setPosition(point);
            target.draw(corner);
        }
    }
}
