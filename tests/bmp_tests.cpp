#include "../include/bmp.h"

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

namespace fs = std::filesystem;
const fs::path test_dir = fs::temp_directory_path() / "bmp_tests";

constexpr int kHeaderSize = 54;
constexpr int kBytesPerPixel = 3;

void Check(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

bool Equal(Pixel a, Pixel b) {
    return a.b == b.b && a.g == b.g && a.r == b.r;
}

ImageBMP MakeImage(int width, int height) {
    ImageBMP image;
    image.width = width;
    image.height = height;
    image.bitDepth = 24;
    image.pixels.resize(static_cast<std::size_t>(width) * height);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            image.at(x, y) = {
                static_cast<std::uint8_t>(10 + x + y * 20),
                static_cast<std::uint8_t>(30 + x + y * 20),
                static_cast<std::uint8_t>(50 + x + y * 20)
            };
        }
    }
    return image;
}

bool EqualImages(const ImageBMP& a, const ImageBMP& b) {
    if (a.width != b.width || a.height != b.height ||
        a.bitDepth != b.bitDepth || a.pixels.size() != b.pixels.size()) {
        return false;
    }
    for (int y = 0; y < a.height; ++y) {
        for (int x = 0; x < a.width; ++x) {
            if (!Equal(a.at(x, y), b.at(x, y))) {
                return false;
            }
        }
    }
    return true;
}

void ExpectError(ImageBMP& image, const std::string& filename) {
    try {
        image.load(filename);
    } catch (const std::runtime_error&) {
        return;
    }
    throw std::runtime_error("Expected runtime_error");
}

void WriteLE(std::vector<unsigned char>& data, std::size_t offset, std::uint32_t value, int count) {
    for (int i = 0; i < count; ++i) {
        data[offset + i] = static_cast<unsigned char>(value >> (8 * i));
    }
}

std::uint64_t TestGetStride(int width) {
    return (static_cast<std::uint64_t>(width) * kBytesPerPixel + 3) / 4 * 4;
}

Pixel ExpectedPixel(int x, int y) {
    return {
        static_cast<std::uint8_t>(10 + x + y * 20),
        static_cast<std::uint8_t>(30 + x + y * 20),
        static_cast<std::uint8_t>(50 + x + y * 20)
    };
}

std::vector<unsigned char> MakeBmp(int width, int raw_height, int offset = kHeaderSize) {
    const int height = raw_height < 0 ? -raw_height : raw_height;
    const auto stride = TestGetStride(width);
    const auto data_size = stride * height;
    std::vector<unsigned char> data(static_cast<std::size_t>(offset + data_size), 0);

    data[0] = 'B';
    data[1] = 'M';
    WriteLE(data, 2, static_cast<std::uint32_t>(data.size()), 4);
    WriteLE(data, 10, static_cast<std::uint32_t>(offset), 4);
    WriteLE(data, 14, 40, 4);
    WriteLE(data, 18, static_cast<std::uint32_t>(width), 4);
    WriteLE(data, 22, static_cast<std::uint32_t>(raw_height), 4);
    WriteLE(data, 26, 1, 2);
    WriteLE(data, 28, 24, 2);
    WriteLE(data, 30, 0, 4);
    WriteLE(data, 34, static_cast<std::uint32_t>(data_size), 4);
    for (int file_y = 0; file_y < height; ++file_y) {
        const int y = raw_height > 0 ? height - 1 - file_y : file_y;
        for (int x = 0; x < width; ++x) {
            const Pixel pixel = ExpectedPixel(x, y);
            const auto position = static_cast<std::size_t>(offset) + file_y * stride + x * kBytesPerPixel;
            data[position] = pixel.b;
            data[position + 1] = pixel.g;
            data[position + 2] = pixel.r;
        }
    }
    return data;
}

void WriteBytes(const std::string& filename, const std::vector<unsigned char>& data) {
    std::ofstream out(filename, std::ios::binary);
    if (!out) {
        throw std::runtime_error("Cannot create test file");
    }
    out.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size()));
    if (!out) {
        throw std::runtime_error("Cannot write test file");
    }
}

void TestSaveAndLoad() {
    for (int width = 1; width <= 4; ++width) {
        ImageBMP original = MakeImage(width, 2);
        const auto filename = test_dir / ("roundtrip_" + std::to_string(width) + ".bmp");
        original.save(filename.string());
        ImageBMP loaded;
        loaded.load(filename.string());

        Check(EqualImages(original, loaded), "Save and load pixels");
        Check(loaded.width == width && loaded.height == 2, "Save and load dimensions");
        std::ifstream in(filename, std::ios::binary);
        std::vector<unsigned char> data((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        const auto stride = TestGetStride(width);
        const auto padding = stride - width * kBytesPerPixel;
        bool correct_padding = true;

        for (int row = 0; row < 2; ++row) {
            const auto start = kHeaderSize + row * stride + width * kBytesPerPixel;
            for (std::uint64_t i = 0; i < padding; ++i) {
                if (data[start + i] != 0) {
                    correct_padding = false;
                }
            }
        }
        Check(correct_padding, "Padding bytes");
        Check(data.size() == kHeaderSize + stride * 2, "BMP file size");
    }
}

void TestRowOrder() {
    for (int raw_height : {2, -2}) {
        const auto filename = test_dir / (raw_height > 0 ? "bottom_up.bmp" : "top_down.bmp");
        WriteBytes(filename.string(), MakeBmp(3, raw_height));
        ImageBMP image;
        image.load(filename.string());
        bool correct = image.width == 3 && image.height == 2;

        for (int y = 0; y < image.height; ++y) {
            for (int x = 0; x < image.width; ++x) {
                if (!Equal(image.at(x, y), ExpectedPixel(x, y))) {
                    correct = false;
                }
            }
        }
        Check(correct, raw_height > 0 ? "Bottom-up row order" : "Top-down row order");
    }
}
void TestPixelOffset() {
    const auto filename = test_dir / "large_offset.bmp";
    WriteBytes(filename.string(), MakeBmp(3, 2, 70));
    ImageBMP image;
    image.load(filename.string());
    bool correct = image.width == 3 && image.height == 2;

    for (int y = 0; y < image.height; ++y) {
        for (int x = 0; x < image.width; ++x) {
            if (!Equal(image.at(x, y), ExpectedPixel(x, y))) {
                correct = false;
            }
        }
    }
    Check(correct, "Pixel offset greater than 54 bytes");
}

void TestInvalidHeaders() {
    const auto valid = MakeBmp(2, 2);
    struct InvalidCase {
        const char* name;
        std::size_t offset;
        std::uint32_t value;
        int count;
    };

    const InvalidCase cases[] = {
        {"Invalid signature", 0, 'X', 1},
        {"Invalid DIB header", 14, 39, 4},
        {"Invalid planes", 26, 2, 2},
        {"Unsupported bit depth", 28, 32, 2},
        {"Unsupported compression", 30, 1, 4},
        {"Invalid pixel offset", 10, 40, 4},
        {"Zero width", 18, 0, 4},
        {"Zero height", 22, 0, 4}
    };

    for (const auto& test : cases) {
        auto data = valid;
        WriteLE(data, test.offset, test.value, test.count);
        const auto filename = test_dir / "invalid.bmp";
        WriteBytes(filename.string(), data);
        ImageBMP image;
        ExpectError(image, filename.string());
        Check(true, test.name);
    }
}

void TestMissingAndTruncatedFiles() {
    ImageBMP image;
    const auto missing = test_dir / "missing.bmp";
    ExpectError(image, missing.string());
    Check(true, "Missing file");
    const auto short_header = test_dir / "short_header.bmp";
    WriteBytes(short_header.string(), std::vector<unsigned char>(20, 0));
    ExpectError(image, short_header.string());
    Check(true, "Truncated header");
    const auto short_pixels = test_dir / "short_pixels.bmp";
    auto data = MakeBmp(3, 2);
    data.resize(kHeaderSize + 5);
    WriteBytes(short_pixels.string(), data);
    ExpectError(image, short_pixels.string());
    Check(true, "Truncated pixel data");
}

bool ExpectAtError(const ImageBMP& image, int x, int y);

void TestAtBounds() {
    ImageBMP image = MakeImage(2, 2);
    Check(Equal(image.at(0, 0), ExpectedPixel(0, 0)), "Mutable at()");
    const ImageBMP& const_image = image;
    Check(Equal(const_image.at(1, 1), ExpectedPixel(1, 1)), "Const at()");
    Check(ExpectAtError(image, -1, 0), "Negative x");
    Check(ExpectAtError(image, 0, -1), "Negative y");
    Check(ExpectAtError(image, 2, 0), "X out of range");
    Check(ExpectAtError(image, 0, 2), "Y out of range");
    Check(ExpectAtError(const_image, 2, 0), "Const at() out of range");
}

bool ExpectAtError(const ImageBMP& image, int x, int y) {
    try {
        image.at(x, y);
    } catch (const std::out_of_range&) {
        return true;
    }
    return false;
}

void TestLoadPreservesPreviousImage() {
    ImageBMP image = MakeImage(2, 2);
    const ImageBMP original = image;
    const auto filename = test_dir / "broken.bmp";
    WriteBytes(filename.string(), std::vector<unsigned char>(20, 0));
    ExpectError(image, filename.string());
    Check(EqualImages(image, original), "Previous image preserved after failed load()");
}

void TestSaveError() {
    ImageBMP image = MakeImage(1, 1);
    const auto filename = test_dir / "missing_directory" / "result.bmp";
    bool error = false;
    try {
        image.save(filename.string());
    } catch (const std::runtime_error&) {
        error = true;
    }
    Check(error, "Save error");
}

int main() {
    try {
        fs::remove_all(test_dir);
        fs::create_directories(test_dir);
        TestSaveAndLoad();
        TestRowOrder();
        TestPixelOffset();
        TestInvalidHeaders();
        TestMissingAndTruncatedFiles();
        TestAtBounds();
        TestLoadPreservesPreviousImage();
        TestSaveError();
        fs::remove_all(test_dir);
        std::cout << "All BMP tests passed\n";
    } catch (const std::exception& e) {
        fs::remove_all(test_dir);
        std::cerr << e.what() << '\n';
        return 1;
    }
    return 0;
}
