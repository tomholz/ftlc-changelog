#include <cstdio>
#include <variant>
struct S { int a[60]; };
struct T { int pad; S s; };
struct Q { char c[3]; short w; };
int main() {
  std::variant<S, T> v = T{};
  for (int i = 0; i < 60; i++) std::get<1>(v).s.a[i] = i;
  v = std::get<1>(v).s;
  int bad = 0;
  for (int i = 0; i < 60; i++) bad += std::get<0>(v).a[i] != i;
  printf("index %d, wrong elements %s\n", (int)v.index(), bad ? "yes" : "none");
}
