#include <expected>
#include <iostream>
struct Yes { bool v; explicit operator bool() const { return v; } };
struct T { int n; Yes operator==(const T& o) const { return {n == o.n}; } };
struct Er { int n; Yes operator==(const Er& o) const { return {n == o.n}; } };
int main() {
  std::expected<T, int> a = T{1}, b = T{1};
  std::cout << (a == b) << (a == T{2});
  std::expected<int, Er> c = std::unexpected(Er{1});
  std::cout << (c == std::unexpected(Er{1}));
  std::expected<void, Er> d = std::unexpected(Er{1}), e;
  std::cout << (d == e) << (d == std::unexpected(Er{1})) << "\n";
}
