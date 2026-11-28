#ifndef RGBCOLOR_H
#define RGBCOLOR_H

#include <cstdint> 
#include <algorithm>

struct RGBColor {
	double r, g, b;

    RGBColor() : r(0), g(0), b(0) {}
    RGBColor(double r, double g, double b) : r(r), g(g), b(b) {}

    // addition
    RGBColor& operator+=(const RGBColor& o) {
        r += o.r; g += o.g; b += o.b; return *this;
    }
    friend RGBColor operator+(RGBColor a, const RGBColor& b) { a += b; return a; }

    // multiplication composante à composante
    RGBColor& operator*=(const RGBColor& o) {
        r *= o.r; g *= o.g; b *= o.b; return *this;
    }
    friend RGBColor operator*(RGBColor a, const RGBColor& b) { a *= b; return a; }

    // multiplication scalaire (membre)
    RGBColor operator*(double s) const {
        return RGBColor(r * s, g * s, b * s);
    }
    RGBColor& operator*=(double s) {
        r *= s; g *= s; b *= s; return *this;
    }

    // division scalaire (membre)
    RGBColor operator/(double s) const {
        return RGBColor(r / s, g / s, b / s);
    }
    RGBColor& operator/=(double s) {
        r /= s; g /= s; b /= s; return *this;
    }

    RGBColor operator/(int s) const {
        return RGBColor(r / s, g / s, b / s);
    }
    RGBColor& operator/=(int s) {
        r /= s; g /= s; b /= s; return *this;
    }

    // scalar * RGBColor (non-membre)
    friend RGBColor operator*(double s, const RGBColor& c) {
        return c * s;
    }

    // conversion util pour sauver (0..255)
    unsigned char to_u8(double v) const {
        double vclamped = std::max(0.0, std::min(1.0, v));
        return static_cast<unsigned char>(vclamped * 255.0 + 0.5);
    }
    // get bytes when saving
    unsigned char r8() const { return to_u8(r); }
    unsigned char g8() const { return to_u8(g); }
    unsigned char b8() const { return to_u8(b); }
};

#endif
