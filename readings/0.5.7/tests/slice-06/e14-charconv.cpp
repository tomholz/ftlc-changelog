#include <charconv>
#include <cstdio>
enum E { A };
enum class F { B };
struct S {};
template <class T> concept To = requires(char* p, T v) { std::to_chars(p, p, v); };
template <class T> concept From = requires(const char* p, T& v) { std::from_chars(p, p, v); };
int main() { std::printf("%d%d%d %d%d%d\n", To<int>, To<F>, To<S>, From<int>, From<E>, From<S>); }
