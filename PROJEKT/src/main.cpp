// Projekt 27 - Animacje poklatkowe (rotoskopia wektorowa)
#include "Model.hpp"
#include <SFML/Graphics/RenderWindow.hpp>
#include <imgui.h>
#include <imgui-SFML.h>

#include <SFML/System/Clock.hpp>
#include <SFML/Window/Event.hpp>
#include <algorithm>
#include <filesystem>

static bool setupGui(sf::RenderWindow& window, const std::filesystem::path&)
{
    if (!ImGui::SFML::Init(window, false))
        return false;

    auto& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.Fonts->AddFontDefault();

    ImGui::StyleColorsDark();
    return ImGui::SFML::UpdateFontTexture();
}

int main(int argc, char* argv[])
{
    auto desktop = sf::VideoMode::getDesktopMode().size;
    sf::Vector2u size{std::min(CanvasWidth, desktop.x * 95 / 100),
                      std::min(CanvasHeight, desktop.y * 85 / 100)};
    sf::RenderWindow window(sf::VideoMode(size), "IUiBG - Animacje poklatkowe",
                            sf::Style::Default, sf::State::Windowed);
    window.setFramerateLimit(60);
    window.setMinimumSize(sf::Vector2u{720, 480});

    std::filesystem::path folder = argc > 0 ? std::filesystem::path(argv[0]).parent_path() : ".";
    if (!setupGui(window, folder))
        return 1;

    bool done = false;
    sf::Clock clock;
    while (!done)
    {
        while (auto event = window.pollEvent())
        {
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>())
                done = true;
        }

        sf::Time elapsed = clock.restart();
        ImGui::SFML::Update(window, elapsed);
        window.clear(sf::Color::White);
        ImGui::Begin("Tools");
        ImGui::Text("Canvas %u x %u", CanvasWidth, CanvasHeight);
        ImGui::End();
        ImGui::SFML::Render(window);
        window.display();
    }

    // Okno korzysta z kursora ImGui, więc zamykamy je jako pierwsze.
    window.close();
    ImGui::SFML::Shutdown();
    return 0;
}
