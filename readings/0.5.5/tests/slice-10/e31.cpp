#include <future>
#include <iostream>
#include <memory>
int live, made;
template <class T> struct Alloc {
  using value_type = T;
  Alloc() = default;
  template <class U> Alloc(const Alloc<U>&) {}
  T* allocate(std::size_t n) { ++made, ++live; return std::allocator<T>().allocate(n); }
  void deallocate(T* p, std::size_t n) { --live; std::allocator<T>().deallocate(p, n); }
  bool operator==(const Alloc&) const { return true; }
};
int main() {
  int n = 7;
  {
    std::promise<int> p(std::allocator_arg, Alloc<int>());
    std::promise<void> q(std::allocator_arg, Alloc<int>());
    std::promise<int&> r(std::allocator_arg, Alloc<int>());
    p.set_value(4), q.set_value(), r.set_value(n);
    q.get_future().get();
    std::cout << p.get_future().get() << r.get_future().get() << " used " << (made > 0) << "\n";
  }
  std::cout << "live " << live << "\n";
}
