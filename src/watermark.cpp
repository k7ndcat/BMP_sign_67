#include "../include/watermark.h"
#include <cmath>
#include <stdexcept>

// Проверка размеров, глубины цвета и количества пикселей
void ValidateImage(const ImageBMP& image) {
    if (image.width <= 0 || image.height <= 0 || image.bitDepth != 24 || 1ULL * image.width * image.height != image.pixels.size()) {
        throw std::runtime_error("Invalid image dimensions or pixel array");
    }
}

Pixel blendPixel(const Pixel& original, const Pixel& mark) {
    Pixel result;

    result.b = (original.b + mark.b) / 2;
    result.g = (original.g + mark.g) / 2;
    result.r = (original.r + mark.r) / 2;

    return result;
}

void applyWatermark(ImageBMP& base, const ImageBMP& mark, Corner corner) {
    ValidateImage(base);
    ValidateImage(mark);

    if (mark.width > base.width || mark.height > base.height)
        throw std::runtime_error("Watermark is larger than base image");

    int start_x = 0;
    int start_y = 0;

    switch (corner) {
        case Corner::TopLeft:
            break;

        case Corner::TopRight:
            start_x = base.width - mark.width;
            break;

        case Corner::BottomLeft:
            start_y = base.height - mark.height;
            break;

        case Corner::BottomRight:
            start_x = base.width - mark.width;
            start_y = base.height - mark.height;
            break;

        default:
            throw std::runtime_error("Invalid corner");
    }

    for (int y = 0; y < mark.height; ++y) {
        for (int x = 0; x < mark.width; ++x) {
            Pixel& original = base.at(start_x + x, start_y + y);
            original = blendPixel(original, mark.at(x, y));
        }
    }
}

ImageBMP resizeWatermarkToTenPercent(const ImageBMP& base, const ImageBMP& mark) {
    ValidateImage(base);
    ValidateImage(mark);

    long long base_area = 1LL * base.width * base.height;
    long long max_area = base_area / 10;

    if (max_area < 1) max_area = 1;

    double mark_area = 1.0 * mark.width * mark.height;
    double scale = std::sqrt(base_area / 10.0 / mark_area);
    double scale_x = 1.0 * base.width / mark.width;
    double scale_y = 1.0 * base.height / mark.height;

    if (scale > scale_x) scale = scale_x;
    if (scale > scale_y) scale = scale_y;

    int width = int(mark.width * scale);
    int height = int(mark.height * scale);

    if (width < 1) width = 1;
    if (height < 1) height = 1;

    if (width > base.width) width = base.width;
    if (height > base.height) height = base.height;

    if (1LL * width * height > max_area) {
        if (width >= height){
            width = max_area / height;
        }else{
            height = max_area / width;
        }
    }

    ImageBMP result;

    result.width = width;
    result.height = height;
    result.bitDepth = mark.bitDepth;
    result.pixels.resize(std::size_t(width) * height);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const int source_x = 1LL * x * mark.width / width;
            const int source_y = 1LL * y * mark.height / height;

            result.at(x, y) = mark.at(source_x, source_y);
        }
    }

    return result;
}