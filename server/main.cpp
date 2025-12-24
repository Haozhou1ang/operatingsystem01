// server/main.cpp
#include "auth/auth.h"
#include "services/paper.h"
#include "protocol/protocol.h"
#include "net/net.h"
#include "storage/fs_storage.h"

#include <iostream>
#include <filesystem>

int main() {
  std::string image_path = "./paper_system.img";
  std::string root = "/paper_system";

  fs::FileSystem fs;
  if (!std::filesystem::exists(image_path)) {
    if (fs.format(image_path) != fs::ErrorCode::OK) {
      std::cerr << "filesystem format failed\n";
      return 1;
    }
  }
  if (fs.mount(image_path) != fs::ErrorCode::OK) {
    std::cerr << "filesystem mount failed\n";
    return 1;
  }

  FsStorage storage(&fs);

  AuthManager auth(root, &storage, /*ttl*/3600);
  if (!auth.Init()) {
    std::cerr << "auth init failed\n";
    return 1;
  }

  PaperService paper(root, &auth, &storage);
  if (!paper.Init()) {
    std::cerr << "paper init failed\n";
    return 1;
  }

  ProtocolRouter router(&auth, &paper);

  TcpServer server("127.0.0.1", 9090, &router);
  if (!server.Start()) return 1;
  fs.unmount();
  return 0;
}
