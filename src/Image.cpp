#include "Image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <iostream>


Image::Image(int width, int height) : m_width(width), m_height(height), m_pixels(width * height, RGBColor()) {}

Image::Image(const std::string& filename)
    : m_width(0), m_height(0)
{
    loadFromFile(filename);
}

RGBColor& Image::operator()(int i, int j) {
	return m_pixels[j * m_width + i];
}

void Image::save(const std::string& filename) const {

    std::string file = filename;
    if (file.size() < 4 || file.substr(file.size() - 4) != ".bmp") {
        file += ".bmp";
    }

    // Each row must be a multiple of 4 bytes
    int rowStride = (3 * m_width + 3) & ~3;

    int fileSize = 54 + rowStride * m_height; // 54 = header size

    std::ofstream ofs(file, std::ios::binary);

    // --- BMP FILE HEADER (14 bytes) ---
    ofs.put('B').put('M');                    // Signature
    writeInt(ofs, fileSize);                  // File size
    writeShort(ofs, 0);                       // Reserved1
    writeShort(ofs, 0);                       // Reserved2
    writeInt(ofs, 54);                        // Pixel data offset

    // --- DIB HEADER (40 bytes) ---
    writeInt(ofs, 40);                        // Header size
    writeInt(ofs, m_width);                   // Image width
    writeInt(ofs, m_height);                  // Image height
    writeShort(ofs, 1);                       // Planes
    writeShort(ofs, 24);                      // Bits per pixel
    writeInt(ofs, 0);                         // Compression (none)
    writeInt(ofs, rowStride * m_height);      // Image size
    writeInt(ofs, 2835);                      // X pixels per meter (~72 DPI)
    writeInt(ofs, 2835);                      // Y pixels per meter
    writeInt(ofs, 0);                         // Colors in color table
    writeInt(ofs, 0);                         // Important color count

    // --- Pixel data ---
    std::vector<uint8_t> row(rowStride);

    for (int y = m_height - 1; y >= 0; --y) { // BMP stores bottom -> top
        for (int x = 0; x < m_width; ++x) {
            const RGBColor& c = m_pixels[y * m_width + x];
            row[x * 3 + 0] = c.b;
            row[x * 3 + 1] = c.g;
            row[x * 3 + 2] = c.r;
        }
        ofs.write(reinterpret_cast<char*>(row.data()), rowStride);
    }
}

void Image::savePNG(const std::string& filename) const {
    std::string file = filename;
    if (file.size() < 4 || file.substr(file.size() - 4) != ".png") {
        file += ".png";
    }

    // Les pixels sont stock�s dans m_pixels (std::vector<RGBColor>)
    // Chaque RGBColor a r,g,b,a (uint8_t)
    // On va exporter en format 3 canaux (RGB)
    std::vector<unsigned char> buffer;
    buffer.reserve(m_width * m_height * 3);

    for (const auto& c : m_pixels) {
        buffer.push_back(c.r);
        buffer.push_back(c.g);
        buffer.push_back(c.b);
    }

    // stb_image_write flippe pas les lignes, donc on peut inverser verticalement si n�cessaire
    stbi_write_png(file.c_str(), m_width, m_height, 3, buffer.data(), m_width * 3);
}

bool Image::loadFromFile(const std::string& filename)
{
    int n; // number of channels
    unsigned char* data = stbi_load(filename.c_str(), &m_width, &m_height, &n, 3);

    if (!data) {
        std::cerr << "Error: could not load image " << filename << std::endl;
        m_width = m_height = 0;
        return false;
    }

    m_pixels.resize(m_width * m_height);

    for (int y = 0; y < m_height; ++y) {
        for (int x = 0; x < m_width; ++x) {
            int idx = (y * m_width + x) * 3;
            RGBColor c;
            c.r = data[idx + 0];
            c.g = data[idx + 1];
            c.b = data[idx + 2];
            m_pixels[y * m_width + x] = c;
        }
    }

    stbi_image_free(data);
    return true;
}