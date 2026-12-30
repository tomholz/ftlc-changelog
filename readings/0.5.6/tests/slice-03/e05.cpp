#include <cstdio>
#include <string>
#include <type_traits>
template <class T> void kind(T) { puts(std::is_pointer_v<T> ? "pointer" : "class"); }
template <class S> void f() {
  printf("%d%d\n", requires(S s) { s.erase(s.data()); }, requires(S s, char* p) { p = s.begin(); });
}
int main() {
  std::string s = "abc";
  kind(s.begin());
  kind(s.cend());
  kind(s.rbegin().base());
  f<std::string>();
}
