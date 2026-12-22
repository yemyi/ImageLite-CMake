import os


def output_path():
    # 无论从哪个目录运行，都生成到 libs/core 的头文件目录
    return os.path.normpath(
        os.path.join(
            os.path.dirname(os.path.abspath(__file__)),
            "..",
            "libs",
            "core",
            "include",
            "imagelite",
            "formats.h",
        )
    )


formats = [
    {
        "name": "JPEG",
        "extension": ".jpg",
        "description": "Joint Photographic Experts Group",
    },
    {"name": "PNG", "extension": ".png", "description": "Portable Network Graphics"},
    {"name": "BMP", "extension": ".bmp", "description": "Bitmap Image File"},
]

with open(output_path(), "w") as f:
    f.write("// Auto-generated file - DO NOT EDIT\n")
    f.write("#pragma once\n\n")
    f.write("#include <array>\n")
    f.write("#include <cstddef>\n")
    f.write("#include <string>\n\n")
    f.write("namespace imagelite {\n\n")

    f.write("struct ImageFormat {\n")
    f.write("    const char* name;\n")
    f.write("    const char* extension;\n")
    f.write("    const char* description;\n")
    f.write("};\n\n")

    f.write(f"constexpr size_t FORMAT_COUNT = {len(formats)};\n\n")

    f.write("constexpr ImageFormat SUPPORTED_FORMATS[] = {\n")
    f.writelines(
        f'    {{ "{fmt["name"]}", "{fmt["extension"]}", "{fmt["description"]}" }},\n'
        for fmt in formats
    )
    f.write("};\n\n")

    f.write("} // namespace imagelite\n")
