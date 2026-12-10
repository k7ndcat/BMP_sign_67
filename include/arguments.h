#pragma once
#include "position.h"
#include <filesystem>
#include <string_view>

struct Arguments {
    std::filesystem::path input;
    std::filesystem::path output;
    Position position = Position::BottomRight;
};

Position parsePosition(std::string_view value);
const char* positionName(Position position);
// Parses syntax only; does not open or create files.
Arguments parseArguments(int argc, const char* const argv[]);
// Checks existing input and output paths; does not create the output.
void validatePaths(const Arguments& arguments);
