#include "../include/watermark.h"
#include <iostream>
#include <stdexcept>

void Check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

bool Equal(Pixel a, Pixel b) {
    return a.b == b.b && a.g == b.g && a.r == b.r;
}

ImageBMP MakeImage(int width, int height, Pixel color = {}) {
    ImageBMP image;
    image.width = width;
    image.height = height;
    image.pixels.resize(std::size_t(width) * height, color);
    return image;
}

void ExpectError(ImageBMP& base, const ImageBMP& mark,
                 bool resize = false, Corner corner = Corner::BottomRight) {
    try {
        if (resize)
            resizeWatermarkToTenPercent(base, mark);
        else
            applyWatermark(base, mark, corner);
    } catch (const std::runtime_error&) {
        return;
    }
    throw std::runtime_error("Expected runtime_error");
}

void TestBlend() {
    Check(Equal(blendPixel({0,0,0}, {255,255,255}), {127,127,127}), "Black and white");
    Check(Equal(blendPixel({255,255,255}, {255,255,255}), {255,255,255}), "Overflow");
    Check(Equal(blendPixel({20,100,200}, {100,200,0}), {60,150,100}), "BGR channels");
    Check(Equal(blendPixel({0,0,0}, {1,1,1}), {}), "Rounding");
}

void TestCorners() {
    const ImageBMP mark = MakeImage(2,2,{200,200,200});
    const Corner corners[] = {Corner::TopLeft, Corner::TopRight, Corner::BottomLeft, Corner::BottomRight};
    for (int i = 0; i < 4; ++i) {
        ImageBMP base = MakeImage(5,5,{100,100,100});
        applyWatermark(base, mark, corners[i]);
        const int sx = (i % 2) * 3, sy = (i / 2) * 3;
        for (int y=0; y<5; ++y) for (int x=0; x<5; ++x) {
            const bool inside = x>=sx && x<sx+2 && y>=sy && y<sy+2;
            Pixel expected = {100,100,100};
            if (inside) expected = {150,150,150};
            Check(Equal(base.at(x,y), expected), "Corner placement");
        }
    }
    ImageBMP base = MakeImage(5,5);
    applyWatermark(base, mark);
    Check(Equal(base.at(4,4), {100,100,100}) && Equal(base.at(0,0), {}), "Default corner");
    applyWatermark(base, base);
    Check(Equal(base.at(4,4), {100,100,100}), "Self overlay");
    Check(Equal(mark.at(0,0), {200,200,200}), "Mark unchanged");
}

void TestErrors() {
    ImageBMP base = MakeImage(5,5,{1,2,3});
    ImageBMP valid = MakeImage(2,2);
    ExpectError(base, MakeImage(6,1));
    ExpectError(base, MakeImage(1,6));
    ExpectError(base, valid, false, static_cast<Corner>(99));
    for (int i=0; i<4; ++i) {
        ImageBMP invalid = valid;
        if (i==0) invalid.width=0;
        if (i==1) invalid.height=-1;
        if (i==2) invalid.bitDepth=32;
        if (i==3) invalid.pixels.pop_back();
        ExpectError(base, invalid);
        ExpectError(invalid, valid);
        ExpectError(base, invalid, true);
        ExpectError(invalid, valid, true);
    }
    for (Pixel p : base.pixels) Check(Equal(p,{1,2,3}), "Base changed after error");
}

void TestResize() {
    ImageBMP mark = MakeImage(48,32,{1,2,3});
    ImageBMP result = resizeWatermarkToTenPercent(MakeImage(64,48),mark);
    Check(result.width==21 && result.height==14 && result.pixels.size()==294, "Resize dimensions");
    Check(mark.width==48 && mark.height==32 && mark.pixels.size()==1536, "Original dimensions");
    ImageBMP tiny = resizeWatermarkToTenPercent(MakeImage(1,1),mark);
    Check(tiny.width==1 && tiny.height==1, "Tiny base");
    ImageBMP thin = resizeWatermarkToTenPercent(MakeImage(1,100),MakeImage(1,1000));
    Check(thin.width==1 && thin.height==10, "Thin image");
    ImageBMP colors = MakeImage(2,2);
    colors.pixels = {{1,2,3},{4,5,6},{7,8,9},{10,11,12}};
    ImageBMP enlarged = resizeWatermarkToTenPercent(MakeImage(10,16),colors);
    Check(enlarged.width==4 && enlarged.height==4, "Enlarge dimensions");
    for(int y=0;y<4;++y) for(int x=0;x<4;++x)
        Check(Equal(enlarged.at(x,y),colors.at(x/2,y/2)), "Nearest neighbor enlargement");
    ImageBMP reduced = resizeWatermarkToTenPercent(MakeImage(5,8),enlarged);
    Check(reduced.width==2 && reduced.height==2, "Reduce dimensions");
    for(int y=0;y<2;++y) for(int x=0;x<2;++x)
        Check(Equal(reduced.at(x,y),colors.at(x,y)), "Nearest neighbor reduction");
}

int main() {
    try {
        TestBlend(); TestCorners(); TestErrors(); TestResize();
        std::cout << "All watermark tests passed\n";
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
    return 0;
}
