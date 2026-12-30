#include <cstdio>
#include <forward_list>
#include <list>
#include <memory>
#include <unordered_map>
static int copies, moves;
template <class T> struct A {
  using value_type = T;
  using propagate_on_container_move_assignment = std::true_type;
  A() = default;
  A(const A&) = default;
  template <class U> A(const A<U>&) {}
  A& operator=(const A&) { ++copies; return *this; }
  A& operator=(A&&) { ++moves; return *this; }
  T* allocate(std::size_t n) { return std::allocator<T>().allocate(n); }
  void deallocate(T* p, std::size_t n) { std::allocator<T>().deallocate(p, n); }
  bool operator==(const A&) const { return true; }
};
template <class C> void t(const char* n) {
  C a, b;
  copies = moves = 0;
  a = std::move(b);
  std::printf("%s copy %d move %d\n", n, copies, moves);
}
int main() {
  t<std::list<int, A<int>>>("list");
  t<std::forward_list<int, A<int>>>("forward_list");
  t<std::unordered_map<int, int, std::hash<int>, std::equal_to<int>, A<std::pair<const int, int>>>>("unordered_map");
}
