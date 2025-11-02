#pragma once

std::string get_postfix(const httplib::Request& req) {
  if (req.has_param("postfix")) {
    return req.get_param_value("postfix");
  }
  return {};
}

std::string get_file_path(const std::string& id, const std::string& postfix) {
  std::string path = id;
  if (!postfix.empty()) {
    path += ("_" + postfix);
  }

  if (path.size() > 255) {
    throw std::invalid_argument("too_long_id");
  }

  path.erase(std::remove_if(path.begin(), path.end(), [](unsigned char c) {
      return !(std::isalnum(c) || c == '_' || c == '-');
  }), path.end());

  return path;
}
