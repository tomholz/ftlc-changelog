#include <cstdio>
#include <type_traits>
#include <vector>
template <class T> void kind(T) { puts(std::is_pointer_v<T> ? "pointer" : "class"); }
template <class V> void f() {
  printf("%d%d%d%d\n", requires(V v, int* p) { p = v.begin(); }, requires(V v, int* p) { v.erase(p); },
         requires(V v) { !v.begin(); }, requires(V v) { v.begin() - v.data(); });
}
int main() {
  std::vector<int> v{1, 2, 3};
  kind(v.begin());
  kind(v.cend());
  kind(v.rbegin().base());
  f<std::vector<int>>();
}
