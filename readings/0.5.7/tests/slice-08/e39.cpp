#include <algorithm>
#include <cstdio>
#include <iterator>
struct Ref {
  int* p;
  operator int() const { return *p; }
  Ref& operator=(int v) { *p = v; return *this; }
  Ref& operator=(const Ref& o) { *p = *o.p; return *this; }
  Ref(int* q) : p(q) {}
  Ref(const Ref&) = default;
};
struct It {
  using value_type = int; using difference_type = long; using pointer = void; using reference = Ref&;
  using iterator_category = std::random_access_iterator_tag;
  mutable Ref r;
  It(int* p) : r(p) {}
  It(const It& o) : r(o.r) {}
  It& operator=(const It& o) { r.p = o.r.p; return *this; }
  Ref& operator*() const { return r; }
  Ref operator[](long n) const { return Ref(r.p + n); }
  It& operator++() { ++r.p; return *this; }
  It operator++(int) { It t = *this; ++r.p; return t; }
  It& operator--() { --r.p; return *this; }
  It operator--(int) { It t = *this; --r.p; return t; }
  It& operator+=(long n) { r.p += n; return *this; }
  It& operator-=(long n) { r.p -= n; return *this; }
  It operator+(long n) const { return It(r.p + n); }
  It operator-(long n) const { return It(r.p - n); }
  long operator-(const It& o) const { return r.p - o.r.p; }
  bool operator==(const It& o) const { return r.p == o.r.p; }
  bool operator!=(const It& o) const { return r.p != o.r.p; }
  bool operator<(const It& o) const { return r.p < o.r.p; }
  bool operator>(const It& o) const { return r.p > o.r.p; }
  bool operator<=(const It& o) const { return r.p <= o.r.p; }
  bool operator>=(const It& o) const { return r.p >= o.r.p; }
};
int main() {
  int a[] = {5, 3, 9, 1, 7};
  std::sort(It(a), It(a + 5));
  for (int i : a) std::printf("%d ", i);
  std::puts("");
}
