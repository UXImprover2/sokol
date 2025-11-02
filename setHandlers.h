#include <set>
#include <string>
#include "config.h"
#include "utils/json.h"

void setHandlers(httplib::Server& serv, const Config& cfg) {
  serv.set_pre_routing_handler([&](const httplib::Request &req, httplib::Response &res) {
    std::cout << req.remote_addr << " " << req.method << " " << req.path << std::endl;
    if (req.path != "/" &&
      cfg.allowed_ips.find(req.remote_addr) == cfg.allowed_ips.end()) {
      std::cerr << req.remote_addr << " forbidden" << std::endl;

      res.status = 403;
      JsonResponse resp;
      resp.setError("ip_forbidden_and_will_be_blocked_if_repeat").pipe(res);
      return httplib::Server::HandlerResponse::Handled;
    }
    return httplib::Server::HandlerResponse::Unhandled;
  });

  serv.set_exception_handler([](const auto& req, auto& res, std::exception_ptr ep) {
    JsonResponse resp;
    try {
      std::rethrow_exception(ep);
    } catch (std::exception& e) {
      std::cerr << e.what() << std::endl;
      resp.setError(e.what());
    } catch (...) {
      std::cerr << "Unknown Exception" << std::endl;
      resp.setError("unknown");
    }
    res.status = 500;
    resp.pipe(res);
  });
}
