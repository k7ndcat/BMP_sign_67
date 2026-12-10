#pragma once
#include <cstdint>
#include <string>
#include <vector>

struct Pixel {
    std::uint8_t b = 0, g = 0, r = 0;
};

class ImageBMP {
public:
    int width = 0;
    int height = 0;
    int bitDepth = 24;
    std::vector<Pixel> pixels;
    void load(const std::string& filename);
    void save(const std::string& filename) const;
    Pixel& at(int x, int y);
    const Pixel& at(int x, int y) const;
};