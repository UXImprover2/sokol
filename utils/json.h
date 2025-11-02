#pragma once

#include "libs/httplib.h"
#include "libs/rapidjson/document.h"
#include "libs/rapidjson/writer.h"
#include "libs/rapidjson/stringbuffer.h"

enum ResponseStatus {
  StatusOk,
  StatusErr,
};

class JsonResponse
{
public:
  JsonResponse() {
    doc.SetObject();
  }

  template<typename K, typename V>
  JsonResponse& allocMember(K key, V value) {
    auto& allocator = doc.GetAllocator();
    doc.AddMember(rapidjson::Value(key, allocator),
      rapidjson::Value(value, allocator),
    allocator);
    return *this;
  }

  template<typename K, typename V>
  JsonResponse& member(K key, V value) {
    auto& allocator = doc.GetAllocator();
    doc.AddMember(rapidjson::Value(key, allocator),
      rapidjson::Value(value),
    allocator);
    return *this;
  }

  JsonResponse& status(const ResponseStatus& st) {
    auto& allocator = doc.GetAllocator();
    if (st == ResponseStatus::StatusOk) {
      doc.AddMember("status",
        rapidjson::Value("ok", allocator),
      allocator);
    } else if (st == ResponseStatus::StatusErr) {
      doc.AddMember("status",
        rapidjson::Value("err", allocator),
      allocator);
    }
    return *this;
  }

  JsonResponse& setError(std::string error) {
    status(StatusErr);

    auto& allocator = doc.GetAllocator();
    doc.AddMember("error",
      rapidjson::Value().SetString(error.c_str(), allocator),
    allocator);

    return *this;
  }

  std::string toString() {
    rapidjson::StringBuffer buffer;
    rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
    doc.Accept(writer);
    return buffer.GetString();
  }

  JsonResponse& pipe(httplib::Response& res) {
    auto str = toString();
    res.set_content(str, "application/json");
    return *this;
  }

  rapidjson::Document doc;
};