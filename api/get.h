#pragma once

#include <filesystem>
#include <fstream>
#include <string>

#include "constants.h"
#include "libs/httplib.h"
#include "utils/common.h"
#include "utils/images.h"
#include "utils/json.h"
#include "utils/media.h"

namespace fs = std::filesystem;

size_t CHUNK_SIZE = 10*1024;

size_t MB0_5 = 0.5*1024*1024;
size_t MB1_5 = 1.5*1024*1024;

enum class Redirect {
  None,
  Orig,
  Prev,
};

std::tuple<Redirect, fs::path, size_t> redirect(const std::string& id, const std::string& postfix, size_t fileSize) {
  auto isPrev = postfix == "prev";
  auto isSprev = postfix == "sprev";
  if (isPrev || isSprev) {
    std::string filename = get_file_path(id, isPrev ? "" : "prev");
    auto highPath = fs::path(UPLOAD_DIR) / filename;

    std::error_code ec;
    size_t highSize = fs::file_size(highPath, ec);
    if (!ec && (
      (isPrev && (highSize <= fileSize || highSize < MB1_5)) ||
      (isSprev && (highSize <= fileSize || (highSize < MB0_5 && highSize < fileSize*10)))
    )) {
      auto imgType = get_image_type(highPath);
      if (imgType != ImageType::NotBrowsable) {
        return {isPrev ? Redirect::Orig : Redirect::Prev, highPath, highSize};
      }
    }
  }
  return {Redirect::None, fs::path(), 0};
}

void apiGet(httplib::Server& serv) {
  serv.Get(R"(/api/get/([A-Za-z0-9_]+))", [&](const httplib::Request& req, httplib::Response& res
  ) {
    JsonResponse resp;

    std::string id = req.matches[1];
    auto postfix = get_postfix(req);

    std::string filename = get_file_path(id, postfix);
    auto filePath = fs::path(UPLOAD_DIR) / filename;

    std::error_code ec;
    size_t fileSize = fs::file_size(filePath, ec);

    auto media = get_media_info(filePath.string());
    if (media.kind == MediaKind::Image) {
      auto redir = redirect(id, postfix, fileSize);
      auto redirTo = std::get<0>(redir);
      if (redirTo != Redirect::None) {
        postfix = redirTo == Redirect::Orig ? "" : "prev";
        res.set_header("X-Redirected", postfix);
        filePath = std::get<1>(redir);
        fileSize = std::get<2>(redir);
        media = get_media_info(filePath.string());
      }
    }

    auto ifs = std::make_shared<std::ifstream>(filePath, std::ios::binary);
    if (!ifs->is_open()) {
      res.status = 500;
      resp.setError("cant_open_file").pipe(res);
      return;
    }

    size_t chunkSize = std::min(fileSize, size_t(CHUNK_SIZE));
    auto chunk = std::make_shared<std::vector<char>>();
    chunk->reserve(chunkSize);

    res.set_content_provider(
      fileSize,
      media.contentType,
      [&, ifs, chunk, chunkSize](size_t offset, size_t length, httplib::DataSink& sink) {
        chunk->resize(chunkSize);
        ifs->read(chunk->data(), std::min(length, chunkSize));
        std::streamsize bytesRead = ifs->gcount();
        if (bytesRead > 0) {
          chunk->resize(static_cast<size_t>(bytesRead));
          sink.write(chunk->data(), chunk->size());
          chunk->clear();
        } else {
          sink.done();
        }
        return true;
      },
      [ifs](bool success) { ifs->close(); }
    );
  });
}
