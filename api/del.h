#pragma once

#include <filesystem>
#include <string>

#include "constants.h"
#include "libs/httplib.h"
#include "utils/common.h"
#include "utils/json.h"

namespace fs = std::filesystem;

void apiDel(httplib::Server& serv) {
  serv.Delete(R"(/api/del/([A-Za-z0-9_]+))", [&](const httplib::Request& req, httplib::Response& res
  ) {
    JsonResponse resp;

    std::string id = req.matches[1];
    auto postfix = get_postfix(req);

    std::string filename = get_file_path(id, postfix);
    auto filePath = fs::path(UPLOAD_DIR) / filename;

    if (fs::remove(filePath)) {
      resp.status(StatusOk).pipe(res);
      return;
    }

    res.status = 404;
    resp.setError("not_found").pipe(res);
  });
}
