#include "AnimationIO.hpp"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <utility>

namespace fs = std::filesystem;

fs::path nextFile(const fs::path& path)
{
    // Zmieniamy tylko numer na końcu nazwy, np. kadr009.png na kadr010.png.
    std::string name = path.stem().u8string();
    auto first = name.find_last_not_of("0123456789");
    std::size_t start = first == std::string::npos ? 0 : first + 1;
    if (start == name.size())
        return {};

    std::size_t i = name.size();
    while (i > start && name[i - 1] == '9')
    {
        name[i - 1] = '0';
        --i;
    }
    if (i == start)
        name.insert(start, "1");
    else
        ++name[i - 1];

    return path.parent_path() / fs::u8path(name + path.extension().u8string());
}

static std::string colorText(sf::Color color)
{
    char text[7];
    std::snprintf(text, sizeof(text), "%02X%02X%02X", color.r, color.g, color.b);
    return text;
}

bool saveAnimation(const fs::path& path, const Animation& animation)
{
    std::ofstream file(path);
    if (!file)
        return false;

    file << "ANIM " << CanvasWidth << ' ' << CanvasHeight << ' ' << animation.fps << '\n';
    fs::path folder = path.has_parent_path() ? path.parent_path() : ".";
    std::string lastBorder, lastFill;
    int lastThickness = 0;

    for (const Frame& frame : animation.frames)
    {
        file << 'F';
        if (!frame.background.empty())
        {
            // Dzięki ścieżce względnej można przenieść cały folder z animacją.
            std::error_code error;
            fs::path relative = fs::relative(frame.background, folder, error);
            if (error || relative.empty())
                relative = frame.background;
            file << ' ' << relative.generic_u8string();
        }
        file << '\n';

        for (const Shape& shape : frame.shapes)
        {
            // Nie powtarzamy tych samych ustawień przy każdej figurze.
            std::string border = colorText(shape.border);
            if (border != lastBorder)
            {
                file << "c " << border << '\n';
                lastBorder = border;
            }
            if (shape.isClosed())
            {
                std::string fill = shape.filled ? colorText(shape.fill) : "-";
                if (fill != lastFill)
                {
                    file << "f " << fill << '\n';
                    lastFill = fill;
                }
            }
            if (shape.thickness != lastThickness)
            {
                file << "t " << shape.thickness << '\n';
                lastThickness = shape.thickness;
            }

            file << shape.type;
            for (float value : shape.values)
                file << ' ' << std::lround(value);
            file << '\n';
        }
    }
    file.close();
    return !file.fail();
}
