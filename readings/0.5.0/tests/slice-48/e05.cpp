#include <cstdio>
#include <map>
#include <set>
#include <unordered_map>
struct S {
  int v = 1;
  std::unordered_map<int, S>::node_type a;
  std::map<int, S>::node_type b;
  std::map<int, S>::insert_return_type* c = nullptr;
  std::map<int, S> d;
};
int main() { S s; s.d[1].v = 5; s.b = s.d.extract(1); printf("%d %d\n", s.b.mapped().v, (int)s.a.empty()); }
