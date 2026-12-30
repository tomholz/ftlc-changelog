#include <cstdio>
#include <memory>
#include <sstream>
#include <syncstream>
template <class T> struct A : std::allocator<T> {
  A() = default;
  template <class U> A(const A<U>&) {}
  template <class U> struct rebind { using other = A<U>; };
};
template <class T> struct B {
  using value_type = T;
  B() = default;
  template <class U> B(const B<U>&) {}
  T* allocate(std::size_t n) { return std::allocator<T>().allocate(n); }
  void deallocate(T* p, std::size_t n) { std::allocator<T>().deallocate(p, n); }
  bool operator==(const B&) const { return true; }
};
int main() {
  std::ostringstream o;
  std::basic_osyncstream<char, std::char_traits<char>, B<char>> s(o);
  s << std::emit_on_flush << "one" << std::flush;
  std::printf("[%s]", o.str().c_str());
  s << std::noemit_on_flush << "two" << std::flush_emit;
  std::printf("[%s]\n", o.str().c_str());
}
