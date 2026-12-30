#include <cstdio>
#include <unordered_set>
enum class C { a };
int calls;
template <> struct std::hash<C> { std::size_t operator()(C c) const { calls++; return (std::size_t)c; } };
int main() {
  std::unordered_set<C> s; for (int i = 0; i < 10; i++) s.insert((C)i);
  calls = 0; s.rehash(1000); printf("hash calls in rehash: %d\n", calls);
}
