#include <vector>
#include <cstdio>
int moves, ctors;
struct S { S* self; int v; S(int x) : self(this), v(x) { ++ctors; } S(S&& o) noexcept : self(this), v(o.v) { ++moves; }
  S& operator=(S&& o) noexcept { v = o.v; ++moves; return *this; } ~S() {} };
int main() {
  std::vector<S> v; v.reserve(2); v.emplace_back(1); v.emplace_back(2);
  moves = ctors = 0;
  v.emplace(v.begin() + 1, 9);
  std::printf("%d ctors %d moves %d %d %d\n", ctors, moves, v[0].v, v[1].v, v[2].v);
}
