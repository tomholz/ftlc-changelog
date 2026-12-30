// string from a range of a one-byte class that converts to char.
#include <cstdio>
#include <string>
struct Up {
  char c;
  operator char() const { return (char)(c - 32); }
};
int main() {
  Up u[3] = {{'a'}, {'b'}, {'c'}};
  std::string s(u, u + 3);
  std::string t;
  t.assign(u, u + 3);
  std::printf("%s %s\n", s.c_str(), t.c_str());
}
