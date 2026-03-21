#pragma once

enum class ImageType {
  NotBrowsable,
  Redirect,
  JPEG,
  PNG,
  GIF,
  WEBP
};

ImageType get_image_type(const std::string& filename) {
  std::ifstream file(filename, std::ios::binary);
  if (!file) return ImageType::NotBrowsable;
  
  unsigned char hd[12] = {0};
  file.read(reinterpret_cast<char*>(hd), sizeof(hd));
  
  if (hd[0] == 0xFF && hd[1] == 0xD8 && hd[2] == 0xFF) {
      return ImageType::JPEG;
  }
  
  if (hd[0] == 0x89 && hd[1] == 0x50 && hd[2] == 0x4E &&
      hd[3] == 0x47 && hd[4] == 0x0D && hd[5] == 0x0A &&
      hd[6] == 0x1A && hd[7] == 0x0A) {
      return ImageType::PNG;
  }
  
  if (hd[0] == 'G' && hd[1] == 'I' && hd[2] == 'F') {
      return ImageType::GIF;
  }
  
  if (hd[0] == 'R' && hd[1] == 'I' && hd[2] == 'F' && hd[3] == 'F' &&
      hd[8] == 'W' && hd[9] == 'E' && hd[10] == 'B' && hd[11] == 'P') {
      return ImageType::WEBP;
  }

  if (hd[0] == 'r' && hd[1] == 'e' && hd[2] == 'd' && hd[3] == 'i' && hd[4] == 'r') {
    return ImageType::Redirect;
  }
  
  return ImageType::NotBrowsable;
}