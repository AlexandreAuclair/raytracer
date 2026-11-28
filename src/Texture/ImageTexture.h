#ifndef IMAGETEXTURE_H
#define IMAGETEXTURE_H

#include "./Texture.h"

#include "../Image.h"

class ImageTexture : public Texture {
public:
	ImageTexture();

	void setImage(const Image& img);
	RGBColor getColor(const Intersection& inter) const;

private:
	std::shared_ptr<Image> m_img;
};

#endif
