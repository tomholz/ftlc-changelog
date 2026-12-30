// vector::emplace in the middle of a full vector: how often is the new element moved?
#include <cstdio>
#include <vector>
struct T {
  int v;
  static inline int made = 0, moved = 0;
  T* self = this;
  explicit T(int x) : v(x) { ++made; }
  T(T&& o) noexcept : v(o.v) { if (v == 9) ++moved; }
  T& operator=(T&& o) noexcept { v = o.v; if (v == 9) ++moved; return *this; }
  ~T() {}
};
int main() {
  std::vector<T> v;
  v.reserve(2);
  v.emplace_back(1);
  v.emplace_back(2);
  while (v.size() < v.capacity()) v.emplace_back(3);
  v.emplace(v.begin() + 1, 9);
  std::printf("%d moved %d\n", v[1].v, T::moved);
}
