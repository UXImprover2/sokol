#pragma once

#include <string>
#include "config.h"
#include "constants.h"
#include "libs/httplib.h"
#include "utils/json.h"

void apiIndex(httplib::Server& serv, const Config& cfg) {
  serv.Get("/", [&](const httplib::Request& req, httplib::Response& res) {
    auto now = std::time(nullptr);

    JsonResponse resp;
    resp.allocMember("sokol", VERSION.c_str());
    resp.member("now", now);
    resp.member("allowed_ip", cfg.allowed_ips.find(req.remote_addr) != cfg.allowed_ips.end());

    resp.pipe(res);
  });
}
