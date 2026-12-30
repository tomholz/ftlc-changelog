#include <cstdio>
#include <unordered_map>
int calls;
struct V { int v; bool operator==(const V& o) const { calls++; return v == o.v; } };
int main() {
  std::unordered_multimap<int, V> a, b;
  for (int i = 0; i < 100; i++) a.insert({1, V{i % 2}}), b.insert({1, V{(i + 1) % 2}});
  bool eq = a == b;
  printf("equal %d, fewer than 5000 comparisons: %d\n", eq, calls < 5000);
}
