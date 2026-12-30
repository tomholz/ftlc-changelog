#include <cstdio>
#include <map>
#include <memory>
#include <utility>
static int swaps;
template <class T> struct A {
  using value_type = T;
  using propagate_on_container_swap = std::true_type;
  int id = 0;
  A(int id) : id(id) {}
  A(const A&) = default;
  template <class U> A(const A<U>& o) : id(o.id) {}
  T* allocate(std::size_t n) { return std::allocator<T>().allocate(n); }
  void deallocate(T* p, std::size_t n) { std::allocator<T>().deallocate(p, n); }
  bool operator==(const A&) const { return true; }
  friend void swap(A& a, A& b) noexcept { std::swap(a.id, b.id); ++swaps; }
};
using M = std::map<int, int, std::less<int>, A<std::pair<const int, int>>>;
int main() {
  M a(A<std::pair<const int, int>>(1)), b(A<std::pair<const int, int>>(2));
  a[1] = 10, b[2] = 20;
  auto x = a.extract(1), y = b.extract(2);
  x.swap(y);
  std::printf("swap: keys %d %d ids %d %d calls %d\n", x.key(), y.key(), x.get_allocator().id, y.get_allocator().id, swaps);
  x = std::move(y);
  std::printf("move: key %d id %d empty %d\n", x.key(), x.get_allocator().id, y.empty());
}
