#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
namespace fs = std::filesystem;
int main() {
  fs::create_directory("dir");
  std::ofstream("dir/one");
  int n = 0;
  std::ranges::for_each(fs::directory_iterator("dir"), fs::directory_iterator(), [&](const auto&) { ++n; });
  std::cout << n << "\n";
}
