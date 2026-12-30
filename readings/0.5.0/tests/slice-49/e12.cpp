#include <cstdio>
#include <unordered_map>
#include <unordered_set>
static int hashes;
struct H { std::size_t operator()(int v) const { hashes++; return v; } };
template <class T> struct A {
  using value_type = T;
  A() = default;
  template <class U> A(const A<U>&) {}
  T* allocate(std::size_t n) { return std::allocator<T>().allocate(n); }
  void deallocate(T* p, std::size_t n) { std::allocator<T>().deallocate(p, n); }
  friend bool operator==(const A&, const A&) { return true; }
};
int main() {
  std::unordered_map<int, int, H> m;
  std::unordered_map<int, int, H, std::equal_to<int>, A<std::pair<const int, int>>> n;
  std::unordered_set<int, H, std::equal_to<int>, A<int>> s;
  int k = 1;
  m.emplace(k, 2);
  int a = hashes; hashes = 0;
  n.emplace(k, 2);
  int b = hashes; hashes = 0;
  s.emplace(k);
  printf("hash calls for one new key: %d %d %d\n", a, b, hashes);
}
