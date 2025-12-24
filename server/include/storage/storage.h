// server/include/storage/storage.h
#pragma once

#include <string>
#include <vector>

class Storage {
public:
  virtual ~Storage() = default;

  virtual bool Mkdirp(const std::string& path) = 0;
  virtual bool WriteTextFile(const std::string& path, const std::string& content) = 0;
  virtual bool ReadTextFile(const std::string& path, std::string& out) = 0;
  virtual bool Exists(const std::string& path) = 0;
  virtual std::vector<std::string> ListFiles(const std::string& path) = 0;
};
