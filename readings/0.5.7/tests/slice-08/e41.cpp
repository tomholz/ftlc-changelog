#include <algorithm>
#include <cstdio>
#include <iterator>
struct S { int v; };
struct Px { S* p; operator S&() const { return *p; } };
struct It {
  using value_type = S; using difference_type = long; using pointer = S*; using reference = S&;
  using iterator_category = std::random_access_iterator_tag;
  S* p;
  S& operator*() const { return *p; }
  S* operator->() const { return p; }
  Px operator[](long n) const { return {p + n}; }
  It& operator++() { ++p; return *this; }
  It operator++(int) { It t = *this; ++p; return t; }
  It& operator--() { --p; return *this; }
  It operator--(int) { It t = *this; --p; return t; }
  It& operator+=(long n) { p += n; return *this; }
  It& operator-=(long n) { p -= n; return *this; }
  It operator+(long n) const { return {p + n}; }
  It operator-(long n) const { return {p - n}; }
  long operator-(const It& o) const { return p - o.p; }
  bool operator==(const It& o) const { return p == o.p; }
  bool operator!=(const It& o) const { return p != o.p; }
  bool operator<(const It& o) const { return p < o.p; }
};
int main() {
  S a[] = {{5}, {4}, {3}};
  auto c = [](const auto& x, const auto& y) { return x.v < y.v; };
  std::printf("%d\n", std::is_heap(It{a}, It{a + 3}, c));
}
