#include <iostream>
#include <utility>
#include <variant>
struct F {
  int operator()(int x) const { return x; }
  int operator()(const char*) const { return -1; }
};
int main() {
  std::variant<int, const char*> v = 3;
  std::cout << v.visit(F()) << std::as_const(v).visit(F()) << std::move(v).visit(F()) << "\n";
}
