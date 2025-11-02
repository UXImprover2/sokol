#pragma once

#include <filesystem>
#include <fstream>
#include <string>
#include "constants.h"
#include "libs/httplib.h"
#include "utils/common.h"
#include "utils/json.h"

namespace fs = std::filesystem;

void apiUpload(httplib::Server& serv) {
  serv.Post(R"(/api/upload/([A-Za-z0-9_]+))", [&](const httplib::Request& req, httplib::Response& res,
    const httplib::ContentReader& reader
  ) {
    JsonResponse resp;

    std::string id = req.matches[1];
    auto postfix = get_postfix(req);

    std::string filename = get_file_path(id, postfix);
    auto filePath = fs::path(UPLOAD_DIR) / filename;

    std::ofstream ofs(filePath, std::ios::binary);
    if (!ofs) {
      res.status = 500;
      resp.setError("cant_open_file").pipe(res);
      return;
    }

    size_t total_written = 0;
    bool error = false;

    reader([&](const char* data, size_t data_length) {
      total_written += data_length;
      if (total_written > MAX_UPLOAD_SIZE) {
        error = true;
        return false;
      }
      ofs.write(data, data_length);
      return true;
    });

    if (error) {
      ofs.close();
      res.status = 413;
      resp.setError("too_large").pipe(res);
      return;
    }

    ofs.close();
    res.status = 200;
    resp.status(StatusOk).pipe(res);
  });
}
