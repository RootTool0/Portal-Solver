import os
from PIL import Image

image_path = "C:/Users/RootTool/Desktop/1234.png"

if not os.path.exists(image_path):
    print(f"Error: File {image_path} not found!")
    os.exit()

img = Image.open(image_path).convert('RGBA')

width, height = img.size
r, g, b, a = img.split()
raw_bytes = Image.merge('RGBA', (b, g, r, a)).tobytes()

total_bytes = len(raw_bytes)
total_pixels = width * height

with open("StandardEditorDefaultThumbnailData.h", 'w', encoding='utf-8') as f:
    f.write("#pragma once\n\n")
    f.write(f"const uint8 StandardEditorDefaultThumbnailData[] = {{\n")
    
    bytes_per_line = 16
    for i in range(0, total_bytes, bytes_per_line):
        chunk = raw_bytes[i:i+bytes_per_line]
        hex_line = ", ".join([f"0x{b:02X}" for b in chunk])
        if i + bytes_per_line < total_bytes:
            hex_line += ","
        f.write(f"    {hex_line}\n")
    
    f.write("};\n")

with open("StandardEditorDefaultThumbnail.h", 'w', encoding='utf-8') as f:
    f.write("#pragma once\n\n")
    
    f.write(f"#define STANDARD_EDITOR_DEFAULT_THUMBNAIL_WIDTH  {width}\n");
    f.write(f"#define STANDARD_EDITOR_DEFAULT_THUMBNAIL_HEIGHT {height}\n\n");
    
    f.write(f"#ifdef __JETBRAINS_IDE__\n");
    f.write(f"static constexpr uint8 StandardEditorDefaultThumbnailData[] = {{}};\n");
    f.write(f"#else\n");
    f.write(f"#include \"Editor/Standard/StandardEditorDefaultThumbnailData.h\"\n");
    f.write(f"#endif\n");
