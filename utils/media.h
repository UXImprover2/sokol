#pragma once

#include <fstream>
#include <string>

enum class MediaKind {
  Unknown,
  Image,
  Video
};

struct MediaInfo {
  std::string contentType;
  MediaKind kind;
};

MediaInfo get_media_info(const std::string& filename) {
  std::ifstream file(filename, std::ios::binary);
  if (!file) return {"application/octet-stream", MediaKind::Unknown};

  unsigned char hd[12] = {0};
  file.read(reinterpret_cast<char*>(hd), sizeof(hd));
  std::streamsize n = file.gcount();
  if (n < 4) return {"application/octet-stream", MediaKind::Unknown};

  if (n >= 3 && hd[0] == 0xFF && hd[1] == 0xD8 && hd[2] == 0xFF)
    return {"image/jpeg", MediaKind::Image};
  if (n >= 8 && hd[0] == 0x89 && hd[1] == 0x50 && hd[2] == 0x4E && hd[3] == 0x47 &&
      hd[4] == 0x0D && hd[5] == 0x0A && hd[6] == 0x1A && hd[7] == 0x0A)
    return {"image/png", MediaKind::Image};
  if (n >= 3 && hd[0] == 'G' && hd[1] == 'I' && hd[2] == 'F')
    return {"image/gif", MediaKind::Image};
  if (n >= 12 && hd[0] == 'R' && hd[1] == 'I' && hd[2] == 'F' && hd[3] == 'F' &&
      hd[8] == 'W' && hd[9] == 'E' && hd[10] == 'B' && hd[11] == 'P')
    return {"image/webp", MediaKind::Image};

  if (n >= 8 && hd[4] == 'f' && hd[5] == 't' && hd[6] == 'y' && hd[7] == 'p')
    return {"video/mp4", MediaKind::Video};
  if (n >= 4 && hd[0] == 0x1A && hd[1] == 0x45 && hd[2] == 0xDF && hd[3] == 0xA3)
    return {"video/webm", MediaKind::Video};
  if (n >= 12 && hd[0] == 'R' && hd[1] == 'I' && hd[2] == 'F' && hd[3] == 'F' &&
      hd[8] == 'A' && hd[9] == 'V' && hd[10] == 'I' && hd[11] == ' ')
    return {"video/x-msvideo", MediaKind::Video};

  return {"application/octet-stream", MediaKind::Unknown};
}
