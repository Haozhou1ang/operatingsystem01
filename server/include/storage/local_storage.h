// server/include/storage/local_storage.h
#pragma once

#include "storage/storage.h"

#include <filesystem>
#include <fstream>
#include <sstream>

class LocalStorage final : public Storage {
public:
  explicit LocalStorage(std::string root_dir) : root_(std::move(root_dir)) {}

  bool Mkdirp(const std::string& path) override {
    return std::filesystem::create_directories(FullPath(path));
  }

  bool WriteTextFile(const std::string& path, const std::string& content) override {
    std::ofstream fout(FullPath(path), std::ios::trunc);
    if (!fout.is_open()) return false;
    fout << content;
    return true;
  }

  bool ReadTextFile(const std::string& path, std::string& out) override {
    std::ifstream fin(FullPath(path));
    if (!fin.is_open()) return false;
    std::ostringstream oss;
    oss << fin.rdbuf();
    out = oss.str();
    return true;
  }

  bool Exists(const std::string& path) override {
    return std::filesystem::exists(FullPath(path));
  }

  std::vector<std::string> ListFiles(const std::string& path) override {
    std::vector<std::string> out;
    const auto full = FullPath(path);
    if (!std::filesystem::exists(full)) return out;
    for (const auto& ent : std::filesystem::directory_iterator(full)) {
      if (!ent.is_regular_file()) continue;
      out.push_back(ent.path().filename().string());
    }
    return out;
  }

private:
  std::string FullPath(const std::string& path) const {
    if (!path.empty() && path.front() == '/') {
      return root_ + path;
    }
    return root_ + "/" + path;
  }

  std::string root_;
};
