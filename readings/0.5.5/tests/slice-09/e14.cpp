#include <filesystem>
#include <iostream>
namespace fs = std::filesystem;
int main() {
  fs::remove("e14link");
  fs::create_symlink("nowhere", "e14link");
  fs::directory_entry e("e14link");
  std::error_code ec;
  bool x = e.exists(ec);
  std::cout << x << ' ' << (ec == std::errc::no_such_file_or_directory) << '\n';
}
