#pragma once
#include "bmp.h"

// Угол размещения водяного знака
enum class Corner {
    TopLeft,
    TopRight,
    BottomLeft,
    BottomRight
};

// Смешивает два пикселя с прозрачностью 50%
// Возвращает новый пиксель
Pixel blendPixel(const Pixel& original, const Pixel& mark);

// Масштабирует водяной знак до 10% площади основного изображения
// Возвращает изображение, уменьшенное на 10%
ImageBMP resizeWatermarkToTenPercent(
    const ImageBMP& base,
    const ImageBMP& mark
);

// Накладывает водяной знак на исходное изображение
// Изменяет base, не изменяя mark
// По умолчанию используется правый нижний угол
void applyWatermark(
    ImageBMP& base,
    const ImageBMP& mark,
    Corner corner = Corner::BottomRight
);