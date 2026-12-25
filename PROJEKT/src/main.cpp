// Projekt 27 - Animacje poklatkowe (rotoskopia wektorowa)
#include "Interface.hpp"
#include <imgui.h>
#include <imgui-SFML.h>

#include <SFML/System/Clock.hpp>
#include <SFML/Window/Event.hpp>
#include <algorithm>
#include <filesystem>

static bool setupGui(sf::RenderWindow& window, const std::filesystem::path& folder)
{
    if (!ImGui::SFML::Init(window, false))
        return false;

    auto& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    auto font = folder / "Roboto-Light.ttf";
    if (std::filesystem::is_regular_file(font))
    {
        // Zakres obejmuje też polskie litery w nazwach plików.
        static const ImWchar letters[] = {0x20, 0x17F, 0};
        io.Fonts->AddFontFromFileTTF(font.u8string().c_str(), 20.f, nullptr, letters);
    }
    if (io.Fonts->Fonts.empty())
        io.Fonts->AddFontDefault();

    ImGui::StyleColorsDark();
    auto& style = ImGui::GetStyle();
    style.FrameRounding = 4;
    style.WindowPadding = {14, 12};
    style.FramePadding = {6, 4};
    style.ItemSpacing = {8, 5};
    style.Colors[ImGuiCol_WindowBg] = {0.09f, 0.11f, 0.15f, 1};
    style.Colors[ImGuiCol_Button] = {0.15f, 0.31f, 0.48f, 1};
    return ImGui::SFML::UpdateFontTexture();
}

static void handleInput(const sf::Event& event, sf::RenderWindow& window, Editor& editor)
{
    const auto& io = ImGui::GetIO();
    if (editor.playing)
        return;

    if (const auto* press = event.getIf<sf::Event::MouseButtonPressed>())
    {
        // Kliknięcie w panel lub poza kartką nie może zostawić śladu.
        if (io.WantCaptureMouse || !window.getViewport(window.getView()).contains(press->position))
            return;

        auto point = window.mapPixelToCoords(press->position);
        if (press->button == sf::Mouse::Button::Left)
            editor.startDrawing(point);
        else if (press->button == sf::Mouse::Button::Right)
            editor.finishLine();
    }
    else if (const auto* release = event.getIf<sf::Event::MouseButtonReleased>())
    {
        if (release->button == sf::Mouse::Button::Left)
            editor.endDrawing(window.mapPixelToCoords(release->position));
    }
    else if (const auto* key = event.getIf<sf::Event::KeyPressed>())
    {
        if (io.WantCaptureKeyboard)
            return;
        if (key->control && key->code == sf::Keyboard::Key::Z)
            editor.undo();
        else if (key->code == sf::Keyboard::Key::Enter)
            editor.finishLine();
        else if (key->code == sf::Keyboard::Key::Escape)
            editor.cancelDrawing();
    }
    else if (event.is<sf::Event::FocusLost>())
        editor.cancelDrawing();
}

int main(int argc, char* argv[])
{
    auto desktop = sf::VideoMode::getDesktopMode().size;
    sf::Vector2u size{std::min(CanvasWidth, desktop.x * 95 / 100),
                      std::min(CanvasHeight, desktop.y * 85 / 100)};
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 4;
    sf::RenderWindow window(sf::VideoMode(size), "IUiBG - Animacje poklatkowe",
                            sf::Style::Default, sf::State::Windowed, settings);
    window.setFramerateLimit(60);
    window.setMinimumSize(sf::Vector2u{720, 480});

    std::filesystem::path folder = argc > 0 ? std::filesystem::path(argv[0]).parent_path() : ".";
    if (!setupGui(window, folder))
        return 1;

    Editor editor;
    Canvas canvas;
    Interface ui;
    sf::Clock clock;
    while (!ui.closeWindow)
    {
        while (auto event = window.pollEvent())
        {
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>())
                ui.exitRequested = true;
            else
                handleInput(*event, window, editor);
        }

        sf::Time elapsed = clock.restart();
        ImGui::SFML::Update(window, elapsed);
        editor.update(elapsed.asSeconds());
        ui.draw(window, editor, canvas);
        canvas.draw(window, editor);
        ImGui::SFML::Render(window);
        window.display();
    }

    // Okno korzysta z kursora ImGui, więc zamykamy je jako pierwsze.
    window.close();
    ImGui::SFML::Shutdown();
    return 0;
}
