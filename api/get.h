#pragma once

#include <filesystem>
#include <fstream>
#include <string>

#include "constants.h"
#include "libs/httplib.h"
#include "utils/common.h"
#include "utils/json.h"

namespace fs = std::filesystem;

size_t CHUNK_SIZE = 10*1024;

void apiGet(httplib::Server& serv) {
  serv.Get(R"(/api/get/([A-Za-z0-9_]+))", [&](const httplib::Request& req, httplib::Response& res
  ) {
    JsonResponse resp;

    std::string id = req.matches[1];
    auto postfix = get_postfix(req);

    std::string filename = get_file_path(id, postfix);
    auto filePath = fs::path(UPLOAD_DIR) / filename;

    auto ifs = std::make_shared<std::ifstream>(filePath, std::ios::binary);
    if (!ifs->is_open()) {
      res.status = 500;
      resp.setError("cant_open_file").pipe(res);
      return;
    }

    size_t fileSize = fs::file_size(filePath);

    size_t chunkSize = std::min(fileSize, size_t(CHUNK_SIZE));
    auto chunk = std::make_shared<std::vector<char>>();
    chunk->reserve(chunkSize);

    res.set_content_provider(
      fileSize,
      "image/png",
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
