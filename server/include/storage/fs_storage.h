// server/include/storage/fs_storage.h
#pragma once

#include "storage/storage.h"

#include "FS.h"

class FsStorage final : public Storage {
public:
  explicit FsStorage(fs::FileSystem* fs) : fs_(fs) {}

  bool Mkdirp(const std::string& path) override {
    return fs_ && fs_->mkdirp(Normalize(path)) == fs::ErrorCode::OK;
  }

  bool WriteTextFile(const std::string& path, const std::string& content) override {
    if (!fs_) return false;
    const auto normalized = Normalize(path);
    if (!fs_->exists(normalized)) {
      if (fs_->create(normalized) != fs::ErrorCode::OK) {
        return false;
      }
    }
    auto result = fs_->writeFile(normalized, content);
    return result.ok();
  }

  bool ReadTextFile(const std::string& path, std::string& out) override {
    if (!fs_) return false;
    auto result = fs_->readFileAsString(Normalize(path));
    if (!result.ok()) return false;
    out = result.value();
    return true;
  }

  bool Exists(const std::string& path) override {
    return fs_ && fs_->exists(Normalize(path));
  }

  std::vector<std::string> ListFiles(const std::string& path) override {
    std::vector<std::string> out;
    if (!fs_) return out;
    auto result = fs_->readdir(Normalize(path));
    if (!result.ok()) return out;
    for (const auto& entry : result.value()) {
      const auto name = entry.getName();
      if (name == "." || name == "..") continue;
      if (entry.file_type != fs::FileType::REGULAR) continue;
      out.push_back(name);
    }
    return out;
  }

private:
  static std::string Normalize(const std::string& path) {
    if (!path.empty() && path.front() == '/') {
      return path;
    }
    return "/" + path;
  }

  fs::FileSystem* fs_;
};
