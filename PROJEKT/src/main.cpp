// Projekt 27 - Animacje poklatkowe
#include <SFML/Graphics.hpp>

int main()
{
    sf::RenderWindow window(sf::VideoMode({1280, 720}), "IUiBG - Animacje poklatkowe");
    window.setFramerateLimit(60);
    while (window.isOpen())
    {
        while (auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        if (!window.isOpen())
            break;
        window.clear(sf::Color::White);
        window.display();
    }
    return 0;
}
