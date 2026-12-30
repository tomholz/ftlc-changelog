#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
namespace fs = std::filesystem;
int main() {
  fs::create_directory("dir");
  std::ofstream("dir/one");
  auto one = [](const auto&) { return true; };
  std::cout << std::ranges::count_if(fs::directory_iterator("dir"), fs::directory_iterator(), one)
            << std::ranges::any_of(fs::directory_iterator("dir"), fs::directory_iterator(), one) << "\n";
}
