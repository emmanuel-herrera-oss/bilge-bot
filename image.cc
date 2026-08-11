#include "image.h"

#include <stdexcept>
#define STB_IMAGE_IMPLEMENTATION
#include "vendor/stb_image.h"

Image::Image(std::string filename) {
  int channels;
  data_ = stbi_load(filename.c_str(), &width_, &height_, &channels, 0);
  if (!data_) {
    throw std::runtime_error("Failed to load image: " + filename);
  }
}

Image::~Image() { stbi_image_free(data_); }

const unsigned char* Image::PixelAt(int x, int y) const {
  return data_ + 4 * (y * width_ + x);
}

int Image::width() const { return width_; }

int Image::height() const { return height_; }
