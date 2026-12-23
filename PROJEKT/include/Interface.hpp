#pragma once

#include "Canvas.hpp"
#include <string>

class Interface
{
public:
    bool exitRequested = false;
    bool closeWindow = false;

    void draw(sf::RenderWindow& window, Editor& editor, Canvas& canvas);

private:
    bool showOptions = true;
    bool showAnimation = true;
    bool showAbout = false;
    std::string status;

    void menu(Editor& editor, Canvas& canvas);
    void tools(Editor& editor);
    void animationPanel(Editor& editor);
    void fileDialogs(Editor& editor, Canvas& canvas);
    void popups();
};
