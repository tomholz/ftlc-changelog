#include <cstdio>
#include <unordered_map>
struct Pin {
  int v;
  Pin(int x) : v(x) {}
  Pin(const Pin&) = delete;
};
int main() {
  std::unordered_multimap<long, Pin> n;
  n.insert(std::pair<int, int>(1, 2));
  printf("%d\n", n.find(1)->second.v);
}
