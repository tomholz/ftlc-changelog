#include <cstdio>
#include <initializer_list>
#include <type_traits>
struct Lit { int n; template <class T> requires std::is_same_v<T, const char (&)[3]> Lit(T&&) : n(3) {} };
struct L { int k; L(std::initializer_list<Lit> l) : k((int)l.size()) {} };
struct E { int v; E(std::initializer_list<int> l, int a = 7) : v((int)l.size() + a) {} };
struct M { int k; M(std::initializer_list<E> l) : k(l.begin()->v + (int)l.size()) {} };
int main() { L l{"ab", "cd"}; M m{{}, {}}; printf("%d %d\n", l.k, m.k); }
