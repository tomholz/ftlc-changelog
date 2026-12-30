#include <expected>
#include <iostream>
struct Yes { bool v; operator bool() const { return v; } };
struct Maybe { bool v; operator bool() const { return v; } };
struct T { int n; Yes operator==(const T& o) const { return {n == o.n}; } };
struct Er { int n; Maybe operator==(const Er& o) const { return {n == o.n}; } };
int main() {
  std::expected<T, Er> a = T{1}, b = T{1}, c = std::unexpected(Er{2});
  std::cout << (a == b) << (a == c) << (c == c) << "\n";
}
