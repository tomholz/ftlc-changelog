#include <filesystem>
#include <fstream>
#include <iostream>
namespace fs = std::filesystem;
int main() {
  fs::path d = fs::current_path() / "e12dir";
  fs::create_directories(d);
  std::ofstream(d / "file") << "x";
  fs::path base = fs::canonical(d);
  for (const char* s : {"file/", "file", "", "none/"})
    std::cout << fs::weakly_canonical(d / s).string().substr(base.string().size()) << '\n';
}
