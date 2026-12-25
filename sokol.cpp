#include <ctime>
#include <filesystem>
#include <iostream>
#define CPPHTTPLIB_THREAD_POOL_COUNT 8
#include "libs/httplib.h"
#include "libs/rapidjson/document.h"
#include "libs/rapidjson/writer.h"
#include "libs/rapidjson/stringbuffer.h"

#include "api/del.h"
#include "api/index.h"
#include "api/upload.h"
#include "api/get.h"
#include "config.h"
#include "setHandlers.h"

namespace fs = std::filesystem;

uint16_t port = 4001;

auto cfg = Config::parse();

int main() {
  fs::create_directories(UPLOAD_DIR);

  httplib::Server serv;

  setHandlers(serv, cfg);

  apiIndex(serv, cfg);
  apiUpload(serv);
  apiGet(serv);
  apiDel(serv);

  std::cout << "sokol listening on " << port << std::endl;

  if (!serv.listen("127.0.0.1", port)) {
    std::cout << "error: port in use" << std::endl;
    return -1;
  }

  return 0;
}
