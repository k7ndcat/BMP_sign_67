#include "fixture_specs.h"
#include <array>
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;
namespace {
void putLE(unsigned char* destination, std::uint32_t value, int count) {
    for (int i = 0; i < count; ++i)
        destination[i] = static_cast<unsigned char>(value >> (8 * i));
}
void generate(const fs::path& directory, const Fixture& fixture, int kind) {
    const int stride = (fixture.width * 3 + 3) / 4 * 4;
    const auto dataSize = static_cast<std::uint32_t>(stride * fixture.height);
    std::array<unsigned char, 54> header{};
    header[0] = 'B'; header[1] = 'M';
    putLE(header.data()+2, 54+dataSize, 4);
    putLE(header.data()+10, 54, 4);
    putLE(header.data()+14, 40, 4);
    putLE(header.data()+18, fixture.width, 4);
    putLE(header.data()+22, fixture.height, 4);
    putLE(header.data()+26, 1, 2);
    putLE(header.data()+28, 24, 2);
    putLE(header.data()+34, dataSize, 4);
    std::ofstream out(directory / fixture.name, std::ios::binary);
    if (!out.is_open()) throw std::runtime_error("Cannot create BMP fixture");
    out.write(reinterpret_cast<const char*>(header.data()), header.size());
    std::vector<unsigned char> row(stride, 0);
    for (int y = fixture.height-1; y >= 0; --y) {
        for (int x = 0; x < fixture.width; ++x) {
            if (kind == 0) {
                row[x*3] = static_cast<unsigned char>(255*x/(fixture.width-1));
                row[x*3+1] = static_cast<unsigned char>(255*y/(fixture.height-1));
                row[x*3+2] = static_cast<unsigned char>(255*(x+y)/(fixture.width+fixture.height-2));
            } else {
                const unsigned char color = kind == 1 ? 0 : 255;
                row[x*3] = row[x*3+1] = row[x*3+2] = color;
            }
        }
        out.write(reinterpret_cast<const char*>(row.data()), row.size());
    }
    out.close();
    if (!out) throw std::runtime_error("Cannot write BMP fixture");
    std::cout << fixture.name << ": " << fixture.width << 'x' << fixture.height << '\n';
}
}
int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: generate_test_images OUTPUT_DIRECTORY\n";
        return 1;
    }
    try {
        fs::create_directories(argv[1]);
        for (std::size_t i = 0; i < fixtures.size(); ++i) generate(argv[1], fixtures[i], static_cast<int>(i));
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
