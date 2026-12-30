#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
int main() {
  std::string s(300000, 'q');
  s += "end";
  { std::ofstream("in.txt") << s; }
  std::filesystem::copy_file("in.txt", "out.txt", std::filesystem::copy_options::overwrite_existing);
  std::ifstream f("out.txt");
  std::string t{std::istreambuf_iterator<char>(f), {}};
  std::cout << (s == t) << '\n';
}
