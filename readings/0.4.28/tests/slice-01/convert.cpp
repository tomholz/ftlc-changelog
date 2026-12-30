#include <string>
#include <vector>
struct A { int x; };
int main() {
  std::string s;
  A* a = &s;
  return a == nullptr;
}
