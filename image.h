#ifndef TINYRDP_IMAGE_H_
#define TINYRDP_IMAGE_H_

#include <string>

/**
 * @brief Lightweight class for reading PNG Images
 */
class Image {
 public:
  /**
   * @brief Load PNG from file system.
   * @param filename Absolute path of the image to load
   */
  Image(std::string filename);
  ~Image();
  /**
   * @brief Returns a pointer to the red component of the pixel at the given
   * position.
   */
  const unsigned char* PixelAt(int x, int y) const;
  int width() const;
  int height() const;

 private:
  unsigned char* data_;
  int width_;
  int height_;
};

#endif
