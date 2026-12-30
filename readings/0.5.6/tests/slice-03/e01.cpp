#include <cstdio>
#include <string>
template <class S> void f() {
  printf("%d", requires(S s) { s.empty(1); });
  printf("%d", requires(S s) { s.clear(1); });
  printf("%d", requires(S s) { s.front(1); });
  printf("%d", requires(S s) { s.at(1, 2); });
  printf("%d", requires(S s) { s.substr(1, 2, 3); });
  printf("%d", requires(S s) { s.find('a', 1, 2, 3); });
  printf("%d", requires(S s) { s.begin(2); });
  printf("%d\n", requires(S s) { s.compare("a", 1); });
}
int main() { f<std::string>(); }
