#include <filesystem>
#include <iostream>
namespace fs = std::filesystem;
int main() {
  std::error_code ec;
  fs::directory_entry e("no/such/entry", ec);
  std::cout << (bool)ec << " [" << e.path().string() << "]\n";
}
