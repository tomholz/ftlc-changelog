#include <cstdio>
#include <unordered_set>
int calls;
struct H { std::size_t operator()(int x) const { calls++; return x; } };
int main() {
  std::unordered_set<int, H> a, b; std::unordered_set<int> c;
  a.reserve(100); b.reserve(100); c.reserve(100);
  for (int i = 0; i < 10; i++) a.insert(i), b.insert(20 + i), c.insert(40 + i);
  calls = 0; a.merge(b); int same = calls;
  calls = 0; a.merge(c);
  printf("size %zu, hash calls: same type %d, other hasher %d\n", a.size(), same, calls);
}
