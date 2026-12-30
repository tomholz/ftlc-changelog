#include <cstdio>
#include <vector>
enum class E { b };
template <class V> void f() {
  printf("%d", requires(V v) { v.empty(1); });
  printf("%d", requires(V v) { v.size(1); });
  printf("%d", requires(V v) { v.clear(1); });
  printf("%d", requires(V v) { v.at(1, 2); });
  printf("%d", requires(V v) { v.push_back(1, 2); });
  printf("%d", requires(V v) { v.begin(1); });
  printf("%d", requires(V v) { v.swap(v, v); });
  printf("%d", requires(V v) { v.at(E::b); });
  printf("%d\n", requires(V v) { v.at("a"); });
}
int main() { f<std::vector<int>>(); }
