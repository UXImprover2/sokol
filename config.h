#pragma once

#include <iostream>
#include <fstream>
#include <sstream>
#include <set>
#include <string>

#include "libs/rapidjson/document.h"
#include "libs/rapidjson/error/en.h"

class Config {
public:
  static Config parse(std::string name = "default") {
    Config cfg;

    cfg.fileName = "config/" + name + ".json";
    std::ifstream ifs(cfg.fileName);
    if (!ifs.is_open()) {
        throw std::runtime_error("cannot open " + cfg.fileName);
    }

    std::stringstream buffer;
    buffer << ifs.rdbuf();
    std::string json_str = buffer.str();

    auto& doc = cfg.doc;

    if (doc.Parse(json_str.c_str()).HasParseError()) {
        throw std::runtime_error("cannot parse JSON in " + cfg.fileName);
    }

    if (!doc.HasMember("allowed_ips")) {
      std::cerr << "Warning: allowed_ips in config is empty, so forbid all!" << std::endl;
    } else {
      if (!doc["allowed_ips"].IsArray()) {
        throw std::runtime_error("allowed_ips is not array");
      }

      const auto& ips = doc["allowed_ips"];
      for (const auto& v : ips.GetArray()) {
          if (v.IsString()) {
              cfg.allowed_ips.insert(v.GetString());
          }
      }
    }

    return cfg;
  }

  std::set<std::string> allowed_ips;
protected:
  std::string fileName;
  rapidjson::Document doc;
};
