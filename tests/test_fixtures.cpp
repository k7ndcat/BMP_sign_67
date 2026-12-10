#include "fixture_specs.h"
#include <filesystem>
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc != 2) return 1;
    try {
        for (std::size_t kind = 0; kind < fixtures.size(); ++kind) {
            const auto& fixture = fixtures[kind];
            const auto bytes = checkFixture((std::filesystem::path(argv[1]) / fixture.name).string(), fixture);
            const int stride = (fixture.width*3+3)/4*4;
            for (int y = 0; y < fixture.height; ++y) {
                const auto row = std::size_t(54 + (fixture.height-1-y)*stride);
                for (int x = 0; x < fixture.width; ++x) {
                    if (kind != 0) {
                        for (int channel = 0; channel < 3; ++channel)
                            if (bytes.at(row+x*3+channel) != (kind == 1 ? 0 : 255))
                                throw std::runtime_error("Wrong monochrome fixture color");
                    }
                }
                for (int pad = fixture.width*3; pad < stride; ++pad)
                    if (bytes.at(row+pad) != 0) throw std::runtime_error("Nonzero padding");
            }
            if (kind == 0) {
                const auto topLeft = std::size_t(54 + (fixture.height-1)*stride);
                const auto bottomRight = std::size_t(54 + (fixture.width-1)*3);
                for (int channel = 0; channel < 3; ++channel)
                    if (bytes.at(topLeft+channel) != 0 || bytes.at(bottomRight+channel) != 255)
                        throw std::runtime_error("Wrong gradient endpoints or row order");
            }
            std::cout << "OK: " << fixture.name << '\n';
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
