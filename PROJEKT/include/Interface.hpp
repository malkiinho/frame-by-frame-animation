#pragma once

#include "Canvas.hpp"
#include <string>

class Interface
{
public:
    bool closeWindow = false;

    void draw(sf::RenderWindow& window, Editor& editor, Canvas& canvas);

private:
    bool showOptions = true;

    void tools(Editor& editor);
};
