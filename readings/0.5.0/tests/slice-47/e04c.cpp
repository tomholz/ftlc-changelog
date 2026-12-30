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
int main(int argc, char**) {
  try {
    if (argc > 5) throw 1;
    std::vector<S> v;
    v.reserve(3);
    for (int i = 0; i < 3; ++i) v.emplace_back(i);
    const S x(9);
    v.push_back(x);
    std::printf("push_back with growth: template %d, copies %d\n", S::tmpl, S::copy);
  } catch (int) {
  }
}
