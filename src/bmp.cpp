#include "../include/bmp.h"
#include <array>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

constexpr std::size_t kBmpHeaderSize = 54;
constexpr std::size_t kBmpInfoHeaderSize = 40;

constexpr int kBmpPlanes = 1;
constexpr int kBmpBitDepth = 24;
constexpr int kBmpCompression = 0;
constexpr int kBytesPerPixel = 3;
constexpr int kRowAlignment = 4;
constexpr int kBitsPerByte = 8;

constexpr std::uint64_t kMaxImagePixels = 100000000;
constexpr std::uint32_t kInt32Max = 0x7fffffffU;
constexpr std::int64_t kUint32Range = 0x100000000LL;
constexpr std::size_t kFileSizeOffset = 2;
constexpr std::size_t kPixelOffset = 10;
constexpr std::size_t kInfoHeaderOffset = 14;
constexpr std::size_t kWidthOffset = 18;
constexpr std::size_t kHeightOffset = 22;
constexpr std::size_t kPlanesOffset = 26;
constexpr std::size_t kBitDepthOffset = 28;
constexpr std::size_t kCompressionOffset = 30;
constexpr std::size_t kDataSizeOffset = 34;

std::uint32_t ReadLE(const unsigned char* data, int count) {
    std::uint32_t value = 0;
    for (int i = 0; i < count; ++i)
        value |= std::uint32_t(data[i]) << (kBitsPerByte * i);
    return value;
}

void WriteLE(unsigned char* data, std::uint32_t value, int count) {
    for (int i = 0; i < count; ++i)
        data[i] = static_cast<unsigned char>(value >> (kBitsPerByte * i));
}

std::int64_t Signed32(std::uint32_t value) {
    return value <= kInt32Max ? value : std::int64_t(value) - kUint32Range;
}

std::uint64_t GetStride(int width) {
    return (std::uint64_t(width) * kBytesPerPixel + kRowAlignment - 1) /
           kRowAlignment * kRowAlignment;
}

void Validate(const ImageBMP& image) {
    if (image.width <= 0 || image.height <= 0 || image.bitDepth != kBmpBitDepth ||
        std::uint64_t(image.width) * image.height != image.pixels.size())
        throw std::runtime_error("Invalid image dimensions or pixel array");
}

Pixel& ImageBMP::at(int x, int y) {
    if (x < 0 || x >= width || y < 0 || y >= height)
        throw std::out_of_range("Pixel coordinates are out of range");

    return pixels.at(std::size_t(y) * width + x);
}

const Pixel& ImageBMP::at(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height)
        throw std::out_of_range("Pixel coordinates are out of range");

    return pixels.at(std::size_t(y) * width + x);
}

void ImageBMP::load(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);

    if (!in.is_open()) {
        std::cerr << "Failed to open file: " << filename << '\n';
        throw std::runtime_error("Failed to open BMP file");
    }

    std::array<unsigned char, kBmpHeaderSize> header{};
    if (!in.read(reinterpret_cast<char*>(header.data()), header.size())) {
        std::cerr << "Incomplete BMP header: " << filename << '\n';
        throw std::runtime_error("Incomplete BMP header");
    }

    if (header[0] != 'B' || header[1] != 'M' ||
        ReadLE(header.data() + kInfoHeaderOffset, 4) != kBmpInfoHeaderSize ||
        ReadLE(header.data() + kPlanesOffset, 2) != kBmpPlanes ||
        ReadLE(header.data() + kBitDepthOffset, 2) != kBmpBitDepth ||
        ReadLE(header.data() + kCompressionOffset, 4) != kBmpCompression) {
        std::cerr << "Unsupported BMP format: " << filename << '\n';
        throw std::runtime_error("Expected uncompressed 24-bit BMP v3");
    }

    const auto width_value = Signed32(ReadLE(header.data() + kWidthOffset, 4));
    const auto raw_height = Signed32(ReadLE(header.data() + kHeightOffset, 4));
    const auto height_value = raw_height < 0 ? -raw_height : raw_height;
    const auto offset = ReadLE(header.data() + kPixelOffset, 4);

    if (width_value <= 0 || width_value > std::numeric_limits<int>::max() ||
        height_value <= 0 || height_value > std::numeric_limits<int>::max() ||
        offset < kBmpHeaderSize) {
        std::cerr << "Invalid BMP dimensions or pixel offset\n";
        throw std::runtime_error("Invalid BMP dimensions or pixel offset");
    }

    const auto row_size = GetStride(static_cast<int>(width_value));
    const auto data_size = row_size * height_value;
    in.seekg(0, std::ios::end);
    const auto file_size = in.tellg();

    if (file_size < 0 || std::uint64_t(file_size) < std::uint64_t(offset) + data_size) {
        std::cerr << "Not enough pixel data in BMP file\n";
        throw std::runtime_error("Not enough pixel data in BMP file");
    }

    if (std::uint64_t(width_value) * height_value > kMaxImagePixels) {
        std::cerr << "Image is too large (maximum 100 million pixels)\n";
        throw std::runtime_error("Image is too large");
    }

    ImageBMP result;
    result.width = static_cast<int>(width_value);
    result.height = static_cast<int>(height_value);
    result.pixels.resize(std::size_t(width_value) * std::size_t(height_value));

    std::vector<unsigned char> row(static_cast<std::size_t>(row_size));
    in.seekg(offset, std::ios::beg);
    for (int file_y = 0; file_y < result.height; ++file_y) {
        if (!in.read(reinterpret_cast<char*>(row.data()), row.size())) {
            std::cerr << "Failed to read BMP row\n";
            throw std::runtime_error("Failed to read BMP row");
        }

        const int y = raw_height > 0 ? result.height - 1 - file_y : file_y;

        for (int x = 0; x < result.width; ++x) {
            const auto i = std::size_t(x) * kBytesPerPixel;
            result.at(x, y) = {row[i], row[i + 1], row[i + 2]};
        }
    }

    *this = std::move(result);
}

void ImageBMP::save(const std::string& filename) const {

    Validate(*this);
    const auto row_size = GetStride(width);
    const auto data_size = row_size * height;
    if (data_size > std::numeric_limits<std::uint32_t>::max() - kBmpHeaderSize) {
        std::cerr << "BMP file size exceeds the header limit\n";
        throw std::runtime_error("BMP file is too large");
    }

    std::array<unsigned char, kBmpHeaderSize> header{};
    header[0] = 'B';
    header[1] = 'M';
    WriteLE(header.data() + kFileSizeOffset, static_cast<std::uint32_t>(kBmpHeaderSize + data_size), 4);
    WriteLE(header.data() + kPixelOffset, kBmpHeaderSize, 4);
    WriteLE(header.data() + kInfoHeaderOffset, kBmpInfoHeaderSize, 4);
    WriteLE(header.data() + kWidthOffset, width, 4);
    WriteLE(header.data() + kHeightOffset, height, 4);
    WriteLE(header.data() + kPlanesOffset, kBmpPlanes, 2);
    WriteLE(header.data() + kBitDepthOffset, kBmpBitDepth, 2);
    WriteLE(header.data() + kDataSizeOffset, static_cast<std::uint32_t>(data_size), 4);

    std::ofstream out(filename, std::ios::binary);
    if (!out.is_open()) {
        std::cerr << "Failed to create file: " << filename << '\n';
        throw std::runtime_error("Failed to create BMP file");
    }

    out.write(reinterpret_cast<const char*>(header.data()), header.size());
    std::vector<unsigned char> row(static_cast<std::size_t>(row_size), 0);
    for (int y = height - 1; y >= 0; --y) {
        for (int x = 0; x < width; ++x) {
            const auto pixel = at(x, y);
            const auto i = std::size_t(x) * kBytesPerPixel;
            row[i] = pixel.b;
            row[i + 1] = pixel.g;
            row[i + 2] = pixel.r;
        }
        out.write(reinterpret_cast<const char*>(row.data()), row.size());
    }

    out.close();
    if (!out) {
        std::cerr << "Failed to write BMP file: " << filename << '\n';
        throw std::runtime_error("Failed to write BMP file");
    }
}
