#include <cstdio>
#include <type_traits>
#include <vector>
// Copying a const S uses the copy constructor; a non-const S prefers the template.
struct S {
  int v;
  static inline int tmpl = 0, copy = 0;
  S(int x) : v(x) {}
  S(const S& o) : v(o.v) { ++copy; }
  template <class U> requires std::is_same_v<U, S&> S(U&& o) : v(o.v) { ++tmpl; }
  S& operator=(const S&) = default;
  ~S() {}
};
int main() {
  std::vector<S> v;
  v.reserve(3);
  for (int i = 0; i < 3; ++i) v.emplace_back(i);
  const S more[2] = {S(7), S(8)};
  v.insert(v.begin() + 1, more, more + 2);
  std::printf("range insert with growth: template %d, copies %d\n", S::tmpl, S::copy);
}
