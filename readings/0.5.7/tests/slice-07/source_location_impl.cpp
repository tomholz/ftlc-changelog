#include <iostream>
#include <source_location>
int main() {
  std::source_location::__impl i{"f.cpp", "g", 3, 4};
  std::cout << i._M_file_name << i._M_line << '\n';
}
