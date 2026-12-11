#pragma once
#include "watermark.h"
#include <filesystem>
#include <string_view>

class Arguments {
public:
    std::filesystem::path input;
    std::filesystem::path output;
    Corner position = Corner::BottomRight;

    static Arguments parse(int argc, const char* const argv[]);
    static Corner parsePosition(std::string_view value);
    static const char* positionName(Corner position);
    void validatePaths() const;
};
