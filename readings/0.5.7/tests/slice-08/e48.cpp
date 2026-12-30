#include <any>
#include <cstdio>
#include <initializer_list>
struct M {
  M(std::initializer_list<int>) {}
  M(M&&) = default;
  M(const M&) = delete;
};
template <class T> constexpr bool can = requires(std::any a, std::initializer_list<int> l) { a.emplace<T>(l); };
int main() { std::printf("%d\n", can<M>); }
