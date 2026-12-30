#include <cstdio>
#include <string>
enum class E : char { b = 'b' };
struct X { explicit operator size_t() const { return 1; } };
template <class S> void f() {
  printf("%d", requires(S s) { s.find(E::b); });
  printf("%d", requires(S s) { s.push_back(E::b); });
  printf("%d", requires(S s, X x) { s.erase(x); });
  printf("%d", requires(S s, int* p) { s.find(p); });
  printf("%d", requires(S s) { s.compare('a'); });
  printf("%d", requires(S s) { s.resize(2, "x"); });
  printf("%d", requires(S s, char* a, const char* b) { s.append(a, b); });
  printf("%d\n", requires(S s) { s.find(0); });
}
int main() { f<std::string>(); }
