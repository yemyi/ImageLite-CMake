// Auto-generated file - DO NOT EDIT
#pragma once

#include <cstddef>

namespace imagelite {

struct ImageFormat {
    const char *name;
    const char *extension;
    const char *description;
};

constexpr size_t FORMAT_COUNT = 3;

constexpr ImageFormat SUPPORTED_FORMATS[] = {
    {"JPEG", ".jpg", "Joint Photographic Experts Group"},
    {"PNG", ".png", "Portable Network Graphics"},
    {"BMP", ".bmp", "Bitmap Image File"},
};

} // namespace imagelite
