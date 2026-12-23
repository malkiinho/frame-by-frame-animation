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
