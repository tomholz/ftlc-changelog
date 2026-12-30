#include <iostream>
#include <span>
namespace n {
struct R { int a[4] = {1, 2, 3, 4}; };
int* begin(R& r) { return r.a; }
int* end(R& r) { return r.a + 4; }
const int* begin(const R& r) { return r.a; }
const int* end(const R& r) { return r.a + 4; }
}
int main() {
  n::R r;
  std::span<int> s(r);
  std::cout << s.size() << s[3] << '\n';
}
