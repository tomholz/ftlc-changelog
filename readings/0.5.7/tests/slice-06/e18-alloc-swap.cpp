#include <cstdio>
#include <memory>
#include <utility>
#include <vector>
static int swaps, copies, moves;
template <class T> struct A {
  using value_type = T;
  using propagate_on_container_swap = std::true_type;
  using propagate_on_container_move_assignment = std::true_type;
  int id = 0;
  A(int id) : id(id) {}
  A(const A&) = default;
  template <class U> A(const A<U>& o) : id(o.id) {}
  A& operator=(const A& o) { id = o.id; ++copies; return *this; }
  A& operator=(A&& o) noexcept { id = o.id; ++moves; return *this; }
  T* allocate(std::size_t n) { return std::allocator<T>().allocate(n); }
  void deallocate(T* p, std::size_t n) { std::allocator<T>().deallocate(p, n); }
  bool operator==(const A& o) const { return id == o.id; }
  friend void swap(A& a, A& b) noexcept { std::swap(a.id, b.id); ++swaps; }
};
int main() {
  std::vector<int, A<int>> a(3, 1, A<int>(1)), b(2, 2, A<int>(2));
  a.swap(b);
  std::printf("swap calls %d ids %d %d\n", swaps, a.get_allocator().id, b.get_allocator().id);
  copies = moves = 0;
  a = std::move(b);
  std::printf("copy assignments %d move assignments %d\n", copies, moves);
}
