#pragma once

#include "Model.hpp"

std::filesystem::path nextFile(const std::filesystem::path& path);
bool saveAnimation(const std::filesystem::path& path, const Animation& animation);
bool loadAnimation(const std::filesystem::path& path, Animation& animation);
