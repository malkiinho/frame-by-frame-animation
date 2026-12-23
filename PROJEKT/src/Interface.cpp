#include "Interface.hpp"
#include <imgui.h>

#include <algorithm>
#include <filesystem>

void Interface::menu(Editor& editor, Canvas&)
{
    if (!ImGui::BeginMainMenuBar())
        return;

    if (ImGui::BeginMenu("File"))
    {
        if (ImGui::MenuItem("New"))
        {
            editor.animation = Animation{};
            editor.playing = false;
            editor.goTo(0);
        }

        ImGui::Separator();
        if (ImGui::MenuItem("Exit"))
            exitRequested = true;
        ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Edit"))
    {
        if (ImGui::MenuItem("Undo", "Ctrl+Z", false, !editor.playing))
            editor.undo();
        ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("View"))
    {
        ImGui::MenuItem("Show tool options", nullptr, &showOptions);
        ImGui::MenuItem("Show animation panel", nullptr, &showAnimation);
        ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Help"))
    {
        if (ImGui::MenuItem("About"))
            showAbout = true;
        ImGui::EndMenu();
    }
    ImGui::EndMainMenuBar();
}

void Interface::tools(Editor& editor)
{
    ImGui::SeparatorText("Tools");
    const char* names[] = {"None", "Polyline", "Curve", "Circle", "Ellipse", "Square", "Triangle"};
    for (int i = 0; i < 7; ++i)
    {
        Tool tool = static_cast<Tool>(i);
        if (i > 0 && i % 2 == 0)
            ImGui::SameLine(145);
        if (ImGui::RadioButton(names[i], editor.tool == tool))
        {
            editor.cancelDrawing();
            editor.tool = tool;
        }
    }

    ImGui::Spacing();
    ImGui::ColorEdit3("Border", editor.border, ImGuiColorEditFlags_DisplayRGB);
    ImGui::ColorEdit3("Fill", editor.fill, ImGuiColorEditFlags_DisplayRGB);
    if (showOptions)
    {
        ImGui::Checkbox("Fill closed shapes", &editor.filled);
        ImGui::SliderInt("Thickness", &editor.thickness, 1, 50, "%d", ImGuiSliderFlags_AlwaysClamp);
    }

    if (editor.tool == Tool::None)
        ImGui::TextDisabled("Select a drawing tool.");
    else if (editor.tool == Tool::Polyline || editor.tool == Tool::Curve)
        ImGui::TextDisabled("Click to add points.\nEnter or RMB to finish.\nEsc to cancel.");
    else
        ImGui::TextDisabled("Drag with the left button.");
}

void Interface::animationPanel(Editor& editor)
{
    ImGui::Spacing();
    ImGui::SeparatorText("Animation");
    ImGui::Text("Frame %zu / %zu", editor.current + 1, editor.animation.frames.size());

    float half = (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x) / 2;
    ImGui::BeginDisabled(editor.playing);
    ImGui::BeginDisabled(editor.current == 0);
    if (ImGui::Button("Previous", {half, 0}))
        editor.goTo(editor.current - 1);
    ImGui::EndDisabled();
    ImGui::SameLine();
    if (ImGui::Button("Next frame", {half, 0}))
        editor.nextFrame();

    if (ImGui::Button("Undo", {half, 0}))
        editor.undo();
    ImGui::SameLine();
    if (ImGui::Button("Clear frame", {half, 0}))
    {
        editor.cancelDrawing();
        editor.frame().shapes.clear();
    }
    ImGui::EndDisabled();

    ImGui::Spacing();
    ImGui::Checkbox("Previous frame layer", &editor.showPrevious);
    ImGui::SliderInt("Opacity", &editor.opacity, 0, 100, "%d%%", ImGuiSliderFlags_AlwaysClamp);
    ImGui::SliderInt("FPS", &editor.animation.fps, 1, 60, "%d", ImGuiSliderFlags_AlwaysClamp);
    if (ImGui::Button(editor.playing ? "Stop" : "Play", {-1, 34}))
        editor.togglePlayback();
}

void Interface::popups()
{
    if (exitRequested)
    {
        ImGui::OpenPopup("Exit");
        exitRequested = false;
    }
    if (showAbout)
    {
        ImGui::OpenPopup("About");
        showAbout = false;
    }

    if (ImGui::BeginPopupModal("Exit", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
    {
        ImGui::TextUnformatted("Are you sure you want to exit?");
        if (ImGui::Button("Yes", {110, 0}))
            closeWindow = true;
        ImGui::SameLine();
        if (ImGui::Button("No", {110, 0}))
            ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
    if (ImGui::BeginPopupModal("About", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
    {
        ImGui::TextUnformatted("Frame-by-frame animation (rotoscoping)");
        ImGui::TextUnformatted("Author: Bartlomiej Malecki");
        if (ImGui::Button("OK", {100, 0}))
            ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
}

void Interface::draw(sf::RenderWindow& window, Editor& editor, Canvas& canvas)
{
    menu(editor, canvas);
    float top = ImGui::GetFrameHeight();
    float width = 314;
    ImGui::SetNextWindowPos({0, top});
    ImGui::SetNextWindowSize({width, ImGui::GetIO().DisplaySize.y - top});
    ImGui::Begin("Sidebar", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize
                               | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
    ImGui::PushItemWidth(178);
    tools(editor);
    if (showAnimation)
        animationPanel(editor);
    ImGui::PopItemWidth();
    ImGui::End();

    popups();
    canvas.fit(window, width, top);
}
