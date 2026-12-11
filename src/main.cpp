#include "arguments.h"
#include "watermark.h"
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string_view>

int main(int argc, char* argv[]) {
    const auto usage = [] {
        std::cout << "Usage: bmp_sign INPUT.bmp OUTPUT.bmp [POSITION]\n"
                  << "Positions: top-left, top-right, bottom-left, bottom-right (default)\n"
                  << "Run from the project directory containing watermark.bmp.\n";
    };
    if (argc == 2 && std::string_view(argv[1]) == "--help") {
        usage();
        return 0;
    }
    try {
        const Arguments arguments = Arguments::parse(argc, argv);
        arguments.validatePaths();
        ImageBMP image, watermark;
        image.load(arguments.input.string());
        watermark.load("watermark.bmp");
        const ImageBMP resized = resizeWatermarkToTenPercent(image, watermark);
        applyWatermark(image, resized, arguments.position);
        image.save(arguments.output.string());
        std::cout << "Saved: " << arguments.output.string() << "\n"
                  << "Image: " << image.width << 'x' << image.height
                  << "; watermark: " << resized.width << 'x' << resized.height
                  << "; corner: " << Arguments::positionName(arguments.position) << '\n';
        return 0;
    } catch (const std::invalid_argument& error) {
        std::cerr << "Argument error: " << error.what() << '\n';
        usage();
        return 2;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
