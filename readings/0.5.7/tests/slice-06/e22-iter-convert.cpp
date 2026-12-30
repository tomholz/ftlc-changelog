#include <cstdio>
#include <vector>
struct Box { std::vector<int>::iterator i; operator std::vector<int>::iterator() const { return i; } };
int main() {
  std::vector<int> v{1, 2, 3};
  auto b = v.begin();
  Box r{b};
  std::printf("%d %d\n", b == r, (int)(v.end() - r));
}
