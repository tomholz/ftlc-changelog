#include <compare>
#include <cstdio>
#include <iterator>
#include <ranges>
#include <vector>
int steps, compares;
struct It {
  using value_type = int; using difference_type = long; using reference = const int&; using pointer = const int*; using iterator_category = std::bidirectional_iterator_tag;
  const int* p = nullptr;
  const int& operator*() const { return *p; } const int& operator[](long n) const { return p[n]; }
  It& operator++() { steps++; ++p; return *this; } It operator++(int) { It o = *this; ++*this; return o; }
  It& operator--() { steps++; --p; return *this; } It operator--(int) { It o = *this; --*this; return o; }
  bool operator==(const It& o) const { compares++; return p == o.p; }
};
struct R { std::vector<int> v = std::vector<int>(100, 1); It begin() const { return {v.data()}; } It end() const { return {v.data() + v.size()}; } std::size_t size() const { return v.size(); } };
int main() {
  R a; auto s = a | std::views::stride(7); auto c = a | std::views::chunk(7);
  steps = 0; std::size_t x = s.size(), y = c.size(); int k = steps; steps = 0;
  auto e = s.end(); auto f = c.end(); (void)e; (void)f;
  printf("sizes %zu %zu; iterator steps: size %d, end %d\n", x, y, k, steps);
}
