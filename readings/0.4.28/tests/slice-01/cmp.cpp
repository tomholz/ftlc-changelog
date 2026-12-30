#include <cstdio>
#include <string>
struct Tag { long t = 5; };
struct D : Tag, std::string { D() : std::string("text") {} };
int main() {
  D d;
  D* p = &d;
  std::string* s = &d;
  std::printf("%d\n", s == p);
}
