#include <cstdio>
#include <unordered_map>
static int allocs;
template <class T> struct A {
  using value_type = T;
  A() = default;
  template <class U> A(const A<U>&) {}
  T* allocate(std::size_t n) { if (n == 1) allocs++; return std::allocator<T>().allocate(n); }
  void deallocate(T* p, std::size_t n) { std::allocator<T>().deallocate(p, n); }
  friend bool operator==(const A&, const A&) { return true; }
};
int main() {
  using M = std::unordered_map<int, int, std::hash<int>, std::equal_to<int>, A<std::pair<const int, int>>>;
  M a, b;
  for (int i = 0; i < 100; i++) a[i] = i, b[i + 50] = -i;
  allocs = 0;
  b = a;
  printf("node allocations during assignment: %d, equal %d\n", allocs, a == b);
}
