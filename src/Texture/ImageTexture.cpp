#include "ImageTexture.h"
#include <algorithm> // clap + min/max

ImageTexture::ImageTexture()
    : m_img(nullptr)
{
}

void ImageTexture::setImage(const Image& img) {
    m_img = std::make_shared<Image>(img);
}

RGBColor ImageTexture::getColor(const Intersection& inter) const {

    double u = inter.u;
    double v = inter.v;

    int w = m_img->width();
    int h = m_img->height();

    v = 1.0 - v;

    // coordonnées pixel flottantes
    double x = u * (w - 1);
    double y = v * (h - 1);

    int x0 = floor(x);
    int y0 = floor(y);
    int x1 = std::min(x0 + 1, w - 1);
    int y1 = std::min(y0 + 1, h - 1);

    double dx = x - x0;
    double dy = y - y0;

    RGBColor C00 = (*m_img)(x0, y0);
    RGBColor C10 = (*m_img)(x1, y0);
    RGBColor C01 = (*m_img)(x0, y1);
    RGBColor C11 = (*m_img)(x1, y1);

    RGBColor C0 = C00 * (1 - dx) + C10 * dx;
    RGBColor C1 = C01 * (1 - dx) + C11 * dx;

    C0 /= 255;
    C1 /= 255;

    return C0 * (1 - dy) + C1 * dy;
}
