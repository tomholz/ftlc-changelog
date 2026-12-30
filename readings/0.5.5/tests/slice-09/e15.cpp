#include <filesystem>
#include <fstream>
#include <iostream>
namespace fs = std::filesystem;
static void run(fs::copy_options o, const char* to) {
  std::error_code ec;
  fs::copy("e15/link", to, o, ec);
  std::cout << (ec == std::errc::invalid_argument) << (ec == std::errc::file_exists) << ' '
            << fs::is_symlink(to) << '\n';
}
int main() {
  fs::remove_all("e15");
  fs::create_directory("e15");
  std::ofstream("e15/file") << "x";
  std::ofstream("e15/other") << "y";
  fs::create_symlink("file", "e15/link");
  run(fs::copy_options::create_symlinks, "e15/new");
  run(fs::copy_options::copy_symlinks, "e15/other");
  run(fs::copy_options::copy_symlinks, "e15/fresh");
}
