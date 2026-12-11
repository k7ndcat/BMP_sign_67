#include "arguments.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <stdexcept>
#include <string>
#include <system_error>

namespace fs = std::filesystem;

namespace {
bool hasBmpExtension(const fs::path& path) {
    std::string extension = path.extension().string();
    std::transform(extension.begin(), extension.end(), extension.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return extension == ".bmp";
}
}

Corner Arguments::parsePosition(std::string_view value) {
    if (value == "top-left") return Corner::TopLeft;
    if (value == "top-right") return Corner::TopRight;
    if (value == "bottom-left") return Corner::BottomLeft;
    if (value == "bottom-right") return Corner::BottomRight;
    throw std::invalid_argument("Unknown position: " + std::string(value));
}

const char* Arguments::positionName(Corner position) {
    switch (position) {
        case Corner::TopLeft: return "top-left";
        case Corner::TopRight: return "top-right";
        case Corner::BottomLeft: return "bottom-left";
        case Corner::BottomRight: return "bottom-right";
    }
    throw std::invalid_argument("Invalid Corner value");
}

Arguments Arguments::parse(int argc, const char* const argv[]) {
    if (argc != 3 && argc != 4)
        throw std::invalid_argument("Expected INPUT.bmp OUTPUT.bmp [POSITION]");
    if (argv == nullptr || argv[1] == nullptr || argv[2] == nullptr ||
        std::string_view(argv[1]).empty() || std::string_view(argv[2]).empty())
        throw std::invalid_argument("Input and output paths must not be empty");
    Arguments result{argv[1], argv[2], Corner::BottomRight};
    if (argc == 4) {
        if (argv[3] == nullptr) throw std::invalid_argument("Corner must not be empty");
        result.position = parsePosition(argv[3]);
    }
    return result;
}

void Arguments::validatePaths() const {
    const auto& arguments = *this;
    if (arguments.input.empty() || arguments.output.empty())
        throw std::runtime_error("Input and output paths must not be empty");
    if (!hasBmpExtension(arguments.input) || !hasBmpExtension(arguments.output))
        throw std::runtime_error("Input and output paths must have a .bmp extension");
    if (!fs::is_regular_file(arguments.input))
        throw std::runtime_error("Input BMP is not a regular file: " + arguments.input.string());
    std::ifstream input(arguments.input, std::ios::binary);
    if (!input.is_open())
        throw std::runtime_error("Cannot read input BMP: " + arguments.input.string());

    // Both textual aliases (./file.bmp) and links must not overwrite an input.
    if (fs::weakly_canonical(arguments.input) == fs::weakly_canonical(arguments.output) ||
        (fs::exists(arguments.output) && fs::equivalent(arguments.input, arguments.output)))
        throw std::runtime_error("Output must differ from the input BMP");

    std::error_code error;
    const auto outputStatus = fs::symlink_status(arguments.output, error);
    if (error && error != std::errc::no_such_file_or_directory)
        throw fs::filesystem_error("Cannot inspect output path", arguments.output, error);
    // Refuse existing outputs and dangling symlinks. Validation never truncates files.
    if (fs::exists(outputStatus) || fs::is_symlink(outputStatus))
        throw std::runtime_error("Output already exists: " + arguments.output.string());

    const fs::path parent = arguments.output.has_parent_path()
        ? arguments.output.parent_path() : fs::current_path();
    if (!fs::is_directory(parent))
        throw std::runtime_error("Output directory does not exist: " + parent.string());
    // Actual write errors must also be handled by ImageBMP::save after integration.
}
