#include "arguments.h"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace fs = std::filesystem;
namespace {
int checks = 0;
void check(bool value, const char* message) {
    ++checks;
    if (!value) throw std::runtime_error(message);
}
void rejects(const std::function<void()>& action) {
    bool rejected = false;
    try { action(); } catch (const std::exception&) { rejected = true; }
    check(rejected, "Expected an error");
}
Arguments parse(std::vector<std::string> values) {
    std::vector<const char*> pointers;
    for (const auto& value : values) pointers.push_back(value.c_str());
    return Arguments::parse(static_cast<int>(pointers.size()), pointers.data());
}
struct TemporaryDirectory {
    fs::path path;
    TemporaryDirectory() {
        const auto id = std::chrono::steady_clock::now().time_since_epoch().count();
        for (int attempt = 0; attempt < 100; ++attempt) {
            path = fs::temp_directory_path() /
                ("bmp67-cli-" + std::to_string(id) + "-" + std::to_string(attempt));
            if (fs::create_directory(path)) return;
        }
        throw std::runtime_error("Cannot create a test directory");
    }
    ~TemporaryDirectory() {
        std::error_code error;
        fs::remove_all(path, error);
    }
};
void writeFile(const fs::path& path) {
    std::ofstream out(path, std::ios::binary);
    // Path validation checks accessibility, not BMP decoding.
    out << "test file contents";
    if (!out) throw std::runtime_error("Cannot create test input");
}
}

int main() {
    try {
        const std::vector<std::string> names{
            "top-left", "top-right", "bottom-left", "bottom-right"};
        const std::vector<Corner> positions{
            Corner::TopLeft, Corner::TopRight, Corner::BottomLeft, Corner::BottomRight};
        for (std::size_t i = 0; i < names.size(); ++i) {
            const auto result = parse({"bmp_sign", "in.bmp", "out.bmp", names[i]});
            check(result.position == positions[i], "Corner parsing");
            check(std::string(Arguments::positionName(result.position)) == names[i], "Corner name");
            check(result.input == "in.bmp" && result.output == "out.bmp", "Paths preserved");
        }
        check(parse({"bmp_sign", "in.bmp", "out.bmp"}).position == Corner::BottomRight,
              "Default bottom-right");
        rejects([] { parse({}); });
        rejects([] { parse({"bmp_sign"}); });
        rejects([] { parse({"bmp_sign", "in.bmp"}); });
        rejects([] { parse({"bmp_sign", "in.bmp", "out.bmp", "top-left", "extra"}); });
        rejects([] { parse({"bmp_sign", "", "out.bmp"}); });
        rejects([] { parse({"bmp_sign", "in.bmp", ""}); });
        rejects([] { parse({"bmp_sign", "in.bmp", "out.bmp", "center"}); });
        rejects([] { parse({"bmp_sign", "in.bmp", "out.bmp", ""}); });
        rejects([] { Arguments::positionName(static_cast<Corner>(99)); });

        TemporaryDirectory directory;
        const fs::path input = directory.path / "input with spaces.BMP";
        const fs::path output = directory.path / "output with spaces.bmp";
        writeFile(input);
        const auto originalSize = fs::file_size(input);
        Arguments good{input, output, Corner::TopLeft};
        good.validatePaths();
        check(!fs::exists(output), "Validation must not create output");
        check(fs::file_size(input) == originalSize, "Validation must not truncate input");
        auto bad = good;
        bad.input = directory.path / "missing.bmp";
        rejects([&] { bad.validatePaths(); });
        bad = good; bad.input = directory.path;
        rejects([&] { bad.validatePaths(); });
        bad = good; bad.input.clear();
        rejects([&] { bad.validatePaths(); });
        bad = good; bad.output.clear();
        rejects([&] { bad.validatePaths(); });
        bad = good; bad.output = directory.path / "output.png";
        rejects([&] { bad.validatePaths(); });
        const fs::path textInput = directory.path / "input.txt";
        writeFile(textInput);
        bad = good; bad.input = textInput;
        rejects([&] { bad.validatePaths(); });
        bad = good; bad.output = input;
        rejects([&] { bad.validatePaths(); });
        bad = good; bad.output = directory.path / "." / input.filename();
        rejects([&] { bad.validatePaths(); });
        bad = good; bad.output = directory.path / "missing-directory" / "output.bmp";
        rejects([&] { bad.validatePaths(); });
        writeFile(output);
        const auto outputSize = fs::file_size(output);
        rejects([&] { good.validatePaths(); });
        check(fs::file_size(output) == outputSize, "Existing output must not be truncated");
        const fs::path outputDirectory = directory.path / "directory.bmp";
        fs::create_directory(outputDirectory);
        bad = good; bad.output = outputDirectory;
        rejects([&] { bad.validatePaths(); });

        std::error_code error;
        const auto hardLink = directory.path / "hard-link.bmp";
        fs::create_hard_link(input, hardLink, error);
        if (!error) {
            bad = good; bad.output = hardLink;
            rejects([&] { bad.validatePaths(); });
        }
        error.clear();
        const auto symlink = directory.path / "link.bmp";
        fs::create_symlink(input, symlink, error);
        if (!error) {
            bad = good; bad.output = symlink;
            rejects([&] { bad.validatePaths(); });
        }
        error.clear();
        const auto dangling = directory.path / "dangling.bmp";
        fs::create_symlink(directory.path / "not-created.bmp", dangling, error);
        if (!error) {
            bad = good; bad.output = dangling;
            rejects([&] { bad.validatePaths(); });
        }
        check(fs::file_size(input) == originalSize, "Input remains intact after rejected paths");
        std::cout << "OK: " << checks << " argument/path checks\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAILED: " << error.what() << '\n';
        return 1;
    }
}
