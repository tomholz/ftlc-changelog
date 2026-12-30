#include <cstdio>
#include <string>
std::string& operator+=(std::string& s, int n) { return s.append("<").append(std::to_string(n)).append(">"); }
int main() {
  std::string s;
  s += 'a';
  s += 5;
  s += "x";
  puts(s.c_str());
}
