// ranges::partial_sort over iterators whose reference is a proxy given by value.
#include <algorithm>
#include <compare>
#include <cstddef>
#include <cstdio>
#include <iterator>
struct Ref {
  int* p;
  operator int() const { return *p; }
  const Ref& operator=(int v) const { *p = v; return *this; }
  const Ref& operator=(const Ref& o) const { *p = *o.p; return *this; }
  Ref(int* q) : p(q) {}
  Ref(const Ref&) = default;
};
template <template <class> class Q, template <class> class U> struct std::basic_common_reference<Ref, int, Q, U> { using type = int; };
template <template <class> class Q, template <class> class U> struct std::basic_common_reference<int, Ref, Q, U> { using type = int; };
struct It {
  using iterator_concept = std::random_access_iterator_tag;
  using iterator_category = std::input_iterator_tag;
  using value_type = int;
  using difference_type = std::ptrdiff_t;
  using reference = Ref;
  int* p = nullptr;
  Ref operator*() const { return Ref(p); }
  Ref operator[](std::ptrdiff_t n) const { return Ref(p + n); }
  It& operator++() { ++p; return *this; }
  It operator++(int) { It t = *this; ++p; return t; }
  It& operator--() { --p; return *this; }
  It operator--(int) { It t = *this; --p; return t; }
  It& operator+=(std::ptrdiff_t n) { p += n; return *this; }
  It& operator-=(std::ptrdiff_t n) { p -= n; return *this; }
  friend It operator+(It a, std::ptrdiff_t n) { a.p += n; return a; }
  friend It operator+(std::ptrdiff_t n, It a) { a.p += n; return a; }
  friend It operator-(It a, std::ptrdiff_t n) { a.p -= n; return a; }
  friend std::ptrdiff_t operator-(It a, It b) { return a.p - b.p; }
  friend auto operator<=>(const It&, const It&) = default;
};
int main() {
  int a[5] = {5, 3, 1, 4, 2};
  std::ranges::partial_sort(It{a}, It{a + 3}, It{a + 5});
  std::printf("%d %d %d\n", a[0], a[1], a[2]);
}
