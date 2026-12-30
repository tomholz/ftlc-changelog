#include <cstdio>
#include <unordered_set>
#include <vector>
template <class T> struct A {
  using value_type = T;
  A() = default;
  template <class U> A(const A<U>&) {}
  T* allocate(std::size_t n) { return std::allocator<T>().allocate(n); }
  void deallocate(T* p, std::size_t n) { std::allocator<T>().deallocate(p, n); }
  friend bool operator==(const A&, const A&) { return true; }
};
int main() {
  std::vector<int> v(1000000, 7);
  std::unordered_set<int, std::hash<int>, std::equal_to<int>, A<int>> s(v.begin(), v.end());
  printf("size %d, more than 100000 buckets: %d\n", (int)s.size(), s.bucket_count() > 100000);
}
