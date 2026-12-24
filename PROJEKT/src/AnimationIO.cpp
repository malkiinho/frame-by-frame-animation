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

static bool readColor(const std::string& text, sf::Color& color)
{
    if (text.size() != 6)
        return false;

    unsigned rgb = 0;
    const char* end = text.data() + text.size();
    auto result = std::from_chars(text.data(), end, rgb, 16);
    if (result.ec != std::errc{} || result.ptr != end)
        return false;

    color = sf::Color((rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255);
    return true;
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

static bool validShape(const Shape& shape)
{
    const auto& v = shape.values;
    switch (shape.type)
    {
        case 'l':
        case 's': return v.size() >= 4 && v.size() % 2 == 0;
        case 'o':
        case 'q': return v.size() == 3 && v[2] > 0;
        case 'e': return v.size() == 4 && v[2] > 0 && v[3] > 0;
        case 'p': return v.size() == 6;
        default:  return false;
    }
}

bool loadAnimation(const fs::path& path, Animation& animation)
{
    std::ifstream file(path);
    std::string line, command;
    if (!std::getline(file, line))
        return false;

    // Najpierw czytamy do kopii. Błąd w pliku nie usunie naszej pracy.
    Animation loaded;
    loaded.frames.clear();
    std::istringstream header(line);
    unsigned width, height;
    if (!(header >> command >> width >> height >> loaded.fps) || command != "ANIM")
        return false;
    if (width != CanvasWidth || height != CanvasHeight)
        return false;
    loaded.fps = std::clamp(loaded.fps, 1, 60);

    Shape style;
    while (std::getline(file, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        std::istringstream row(line);
        if (!(row >> command))
            continue;

        if (command == "F")
        {
            Frame frame;
            std::string background;
            std::getline(row >> std::ws, background);
            if (!background.empty())
                frame.background = (path.parent_path() / fs::u8path(background)).lexically_normal();
            loaded.frames.push_back(std::move(frame));
        }
        else if (command == "c" || command == "f")
        {
            std::string color;
            row >> color;
            if (command == "c")
            {
                if (!readColor(color, style.border))
                    return false;
            }
            else
            {
                style.filled = color != "-";
                if (style.filled && !readColor(color, style.fill))
                    return false;
            }
        }
        else if (command == "t")
        {
            if (!(row >> style.thickness) || style.thickness < 1 || style.thickness > 50)
                return false;
        }
        else
        {
            if (command.size() != 1 || loaded.frames.empty())
                return false;

            Shape shape = style;
            shape.type = command[0];
            shape.filled = style.filled && shape.isClosed();
            float value;
            while (row >> std::ws && !row.eof())
            {
                if (!(row >> value) || !std::isfinite(value) || std::abs(value) > 1000000.f)
                    return false;
                shape.values.push_back(value);
            }
            if (!validShape(shape))
                return false;
            loaded.frames.back().shapes.push_back(std::move(shape));
        }
    }

    if (file.bad() || loaded.frames.empty())
        return false;
    animation = std::move(loaded);
    return true;
}
