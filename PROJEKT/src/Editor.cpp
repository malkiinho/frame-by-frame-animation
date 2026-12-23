#include "Editor.hpp"
#include "AnimationIO.hpp"
#include "Shapes.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <utility>

Frame& Editor::frame()
{
    return animation.frames[current];
}

void Editor::goTo(std::size_t index)
{
    cancelDrawing();
    current = index;
}

void Editor::nextFrame()
{
    // Nową klatkę dodajemy dopiero na końcu animacji.
    if (current + 1 == animation.frames.size())
    {
        Frame next;
        next.background = nextFile(frame().background);
        std::error_code error;
        if (next.background.empty() || !std::filesystem::is_regular_file(next.background, error))
            next.background = frame().background;

        animation.frames.push_back(std::move(next));
    }
    goTo(current + 1);
}

void Editor::togglePlayback()
{
    cancelDrawing();
    playing = !playing;
    timer = 0;
}

void Editor::update(float seconds)
{
    if (!playing)
        return;

    timer += seconds;
    float duration = 1.f / animation.fps;
    while (timer >= duration)
    {
        timer -= duration;
        current = (current + 1) % animation.frames.size();
    }
}

static sf::Color toColor(const float rgb[3])
{
    // ImGui podaje kolor od 0 do 1, a SFML od 0 do 255.
    auto channel = [](float value)
    {
        return static_cast<std::uint8_t>(std::round(std::clamp(value, 0.f, 1.f) * 255));
    };
    return {channel(rgb[0]), channel(rgb[1]), channel(rgb[2])};
}

Shape Editor::newShape() const
{
    Shape shape;
    shape.border = toColor(border);
    shape.fill = toColor(fill);
    shape.filled = filled;
    shape.thickness = thickness;
    return shape;
}

void Editor::startDrawing(sf::Vector2f point)
{
    if (playing || tool == Tool::None)
        return;

    if (tool == Tool::Polyline || tool == Tool::Curve)
        points.push_back({std::round(point.x), std::round(point.y)});
    else
        dragStart = point;
}

void Editor::endDrawing(sf::Vector2f point)
{
    if (!dragStart)
        return;

    if (auto shape = makeDrag(tool, *dragStart, point, newShape()))
        frame().shapes.push_back(std::move(*shape));
    dragStart.reset();
}

Shape Editor::makeLine() const
{
    Shape line = newShape();
    line.type = tool == Tool::Polyline ? 'l' : 's';
    line.filled = false;
    for (auto point : points)
    {
        line.values.push_back(point.x);
        line.values.push_back(point.y);
    }
    return line;
}

void Editor::finishLine()
{
    if (points.size() >= 2)
        frame().shapes.push_back(makeLine());
    points.clear();
}

void Editor::cancelDrawing()
{
    points.clear();
    dragStart.reset();
}

void Editor::undo()
{
    if (!points.empty())
        points.pop_back();
    else if (dragStart)
        dragStart.reset();
    else if (!frame().shapes.empty())
        frame().shapes.pop_back();
}

std::optional<Shape> Editor::preview(sf::Vector2f mouse) const
{
    if (dragStart)
        return makeDrag(tool, *dragStart, mouse, newShape());

    if (points.empty())
        return std::nullopt;

    // Ostatni odcinek prowadzi do kursora, ale jeszcze go nie zapisujemy.
    Shape line = makeLine();
    line.values.push_back(mouse.x);
    line.values.push_back(mouse.y);
    return line;
}
