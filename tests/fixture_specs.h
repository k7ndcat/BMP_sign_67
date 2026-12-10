#pragma once
#include <array>
#include <cstdint>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

struct Fixture {
    const char* name;
    int width;
    int height;
};
inline constexpr std::array<Fixture, 3> fixtures{{
    {"gradient_321x181.bmp", 321, 181},
    {"black_64x64.bmp", 64, 64},
    {"white_121x81.bmp", 121, 81}
}};

// Test-only reader: verifies fixtures before ImageBMP is merged into main.
inline std::uint32_t readLE(const std::vector<unsigned char>& bytes, std::size_t offset, int count) {
    std::uint32_t value = 0;
    for (int i = 0; i < count; ++i)
        value |= std::uint32_t(bytes.at(offset + i)) << (8 * i);
    return value;
}
inline std::vector<unsigned char> checkFixture(const std::string& path, const Fixture& expected) {
    std::ifstream input(path, std::ios::binary);
    if (!input.is_open()) throw std::runtime_error("Cannot open fixture: " + path);
    std::vector<unsigned char> bytes{std::istreambuf_iterator<char>(input),
                                     std::istreambuf_iterator<char>()};
    const auto stride = (expected.width * 3 + 3) / 4 * 4;
    if (bytes.size() != std::size_t(54 + stride * expected.height) ||
        bytes.at(0) != 'B' || bytes.at(1) != 'M' || readLE(bytes, 2, 4) != bytes.size() ||
        readLE(bytes, 10, 4) != 54 || readLE(bytes, 14, 4) != 40 ||
        readLE(bytes, 18, 4) != std::uint32_t(expected.width) ||
        readLE(bytes, 22, 4) != std::uint32_t(expected.height) ||
        readLE(bytes, 26, 2) != 1 || readLE(bytes, 28, 2) != 24 ||
        readLE(bytes, 30, 4) != 0 || readLE(bytes, 34, 4) != std::uint32_t(stride * expected.height))
        throw std::runtime_error("Invalid fixture header: " + path);
    return bytes;
}
