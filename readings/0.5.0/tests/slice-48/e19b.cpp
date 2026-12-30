#include <compare>
#include <cstdio>
#include <iterator>
#include <ranges>
#include <vector>
int steps, compares;
struct It {
  using value_type = int; using difference_type = long; using reference = const int&; using pointer = const int*; using iterator_category = std::random_access_iterator_tag;
  const int* p = nullptr;
  const int& operator*() const { return *p; } const int& operator[](long n) const { return p[n]; }
  It& operator++() { steps++; ++p; return *this; } It operator++(int) { It o = *this; ++*this; return o; }
  It& operator--() { steps++; --p; return *this; } It operator--(int) { It o = *this; --*this; return o; }
  It& operator+=(long n) { p += n; return *this; } It& operator-=(long n) { p -= n; return *this; }
  friend It operator+(It a, long n) { return a += n; } friend It operator+(long n, It a) { return a += n; } friend It operator-(It a, long n) { return a -= n; }
  friend long operator-(const It& a, const It& b) { return a.p - b.p; } auto operator<=>(const It& o) const { return p <=> o.p; }
  bool operator==(const It& o) const { compares++; return p == o.p; }
};
struct R { std::vector<int> v = std::vector<int>(100, 1); It begin() const { return {v.data()}; } It end() const { return {v.data() + v.size()}; } std::size_t size() const { return v.size(); } };
int main() {
  R a; auto s = a | std::views::slide(50);
  steps = 0; auto i = s.begin(); int b = steps; steps = 0;
  auto w = *i; int d = steps;
  printf("size %ld; iterator steps: begin %s, dereference %d\n", (long)std::ranges::distance(w), b < 10 ? "below 10" : "10 or more", d);
}
