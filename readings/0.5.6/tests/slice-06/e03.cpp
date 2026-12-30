#include <cstdio>
#include <memory>
#include <string>
#include <type_traits>
template <class T> struct Al {
  using value_type = T;
  Al() = default;
  template <class U> Al(const Al<U>&) {}
  T* allocate(std::size_t n) { return std::allocator<T>().allocate(n); }
  void deallocate(T* p, std::size_t n) { std::allocator<T>().deallocate(p, n); }
  template <class U> bool operator==(const Al<U>&) const { return true; }
};
using S = std::basic_string<char, std::char_traits<char>, Al<char>>;
int main() {
  S s("hello");
  s.insert(s.begin() + 1, 'x');
  s.erase(s.begin());
  s.replace(s.begin(), s.begin() + 1, "yy");
  std::printf("%s %d %d\n", s.c_str(), std::is_pointer_v<S::iterator>,
              std::is_same_v<S::reverse_iterator, std::reverse_iterator<S::iterator>>);
}
