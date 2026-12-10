#include "arguments.h"
#include "fixture_specs.h"
#include "watermark.h"
#include <filesystem>
#include <iostream>

void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}
bool equal(Pixel a, Pixel b) { return a.b == b.b && a.g == b.g && a.r == b.r; }
// The key case is top-left. Other corners run exactly the same assertions.
void testWatermark(const std::string& input, const std::string& markPath,
                   const std::string& outputPath,
                   Corner corner = Corner::TopLeft) {
    const auto name = std::filesystem::path(input).filename().string();
    const Fixture* selected = nullptr;
    for (const auto& fixture : fixtures)
        if (name == fixture.name) selected = &fixture;
    check(selected != nullptr, "Unknown fixture");
    checkFixture(input, *selected);
    ImageBMP base, mark;
    base.load(input); mark.load(markPath);
    const ImageBMP before = base;
    const auto resized = resizeWatermarkToTenPercent(base, mark);
    const long long area = 1LL * base.width * base.height;
    const long long markArea = 1LL * resized.width * resized.height;
    check(resized.width > 0 && resized.height > 0, "Empty watermark");
    check(resized.width <= base.width && resized.height <= base.height, "Watermark does not fit");
    check(markArea <= area / 10, "Watermark exceeds ten percent");
    // For these non-extreme fixtures, integer rounding loses less than one
    // row plus one column relative to the target area.
    check(area / 10.0 - markArea <= resized.width + resized.height + 1,
          "Watermark is too far below target area");
    const bool right = corner == Corner::TopRight || corner == Corner::BottomRight;
    const bool bottom = corner == Corner::BottomLeft || corner == Corner::BottomRight;
    const int sx = right ? base.width - resized.width : 0;
    const int sy = bottom ? base.height - resized.height : 0;
    applyWatermark(base, resized, corner);
    check(base.width == before.width && base.height == before.height, "Base dimensions changed");
    int changed = 0;
    for (int y = 0; y < base.height; ++y) for (int x = 0; x < base.width; ++x) {
        Pixel expected = before.at(x, y);
        if (x >= sx && x < sx + resized.width && y >= sy && y < sy + resized.height) {
            const Pixel m = resized.at(x - sx, y - sy);
            expected = {static_cast<std::uint8_t>((expected.b + m.b) / 2),
                        static_cast<std::uint8_t>((expected.g + m.g) / 2),
                        static_cast<std::uint8_t>((expected.r + m.r) / 2)};
        }
        check(equal(base.at(x, y), expected), "Wrong blended pixel or changed outside region");
        if (!equal(base.at(x, y), before.at(x, y))) ++changed;
    }
    check(changed > 0, "Watermark changed no pixels");
    const std::filesystem::path output = outputPath;
    base.save(output.string());
    ImageBMP restored; restored.load(output.string());
    check(restored.width == base.width && restored.height == base.height, "Roundtrip dimensions");
    check(restored.pixels.size() == base.pixels.size(), "Roundtrip pixel count");
    for (std::size_t i = 0; i < base.pixels.size(); ++i)
        check(equal(base.pixels[i], restored.pixels[i]), "Roundtrip pixels");
    std::cout << "OK: " << name << " / " << Arguments::positionName(corner)
              << " -> " << output << '\n';
}

int main(int argc, char* argv[]) {
    if (argc != 5) return 1;
    try {
        const Corner corner = Arguments::parsePosition(argv[2]);
        if (corner == Corner::TopLeft)
            testWatermark(argv[1], argv[3], argv[4]);
        else
            testWatermark(argv[1], argv[3], argv[4], corner);
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n'; return 1;
    }
}
