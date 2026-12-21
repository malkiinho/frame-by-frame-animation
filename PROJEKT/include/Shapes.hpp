#pragma once

#include "Model.hpp"
#include <SFML/Graphics/RenderTarget.hpp>
#include <optional>

std::optional<Shape> makeDrag(Tool tool, sf::Vector2f start, sf::Vector2f end, Shape shape);
void drawShape(sf::RenderTarget& target, const Shape& shape);
