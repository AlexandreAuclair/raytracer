#ifndef IMAGE_H
#define IMAGE_H

#include <vector>
#include <fstream>
#include <string>

#include "RGBColor.h"

class Image {
public:
	Image(int width, int height);
    Image(const std::string& filename);

    bool loadFromFile(const std::string& filename);
	RGBColor& operator()(int i, int j);

    void save(const std::string& filename) const;
    void savePNG(const std::string& filename) const;

    int width() { return m_width; }
    int height() { return m_height; }

private:
    static void writeInt(std::ofstream& ofs, int value) {
        ofs.put(value & 0xFF);
        ofs.put((value >> 8) & 0xFF);
        ofs.put((value >> 16) & 0xFF);
        ofs.put((value >> 24) & 0xFF);
    }

    static void writeShort(std::ofstream& ofs, int value) {
        ofs.put(value & 0xFF);
        ofs.put((value >> 8) & 0xFF);
    }

	int m_width, m_height;
	std::vector<RGBColor> m_pixels;
};

#endif
