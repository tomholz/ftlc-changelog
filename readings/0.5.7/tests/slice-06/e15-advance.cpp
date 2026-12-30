#include <cstdio>
#include <forward_list>
#include <iterator>
template <class I> struct Wrap {
  using iterator_category = typename std::iterator_traits<I>::iterator_category;
  using value_type = typename std::iterator_traits<I>::value_type;
  using difference_type = std::ptrdiff_t;
  using pointer = typename std::iterator_traits<I>::pointer;
  using reference = typename std::iterator_traits<I>::reference;
  I i;
  reference operator*() const { return *i; }
  Wrap& operator++() { ++i; return *this; }
  Wrap& operator--() { --i; return *this; }
  bool operator==(const Wrap& o) const { return i == o.i; }
};
int main() {
  std::forward_list<int> l{1, 2, 3};
  Wrap<std::forward_list<int>::iterator> w{l.begin()};
  std::advance(w, 2);
  std::printf("%d\n", *w);
}
