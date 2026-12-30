#include <iostream>
#include <memory>
#include <type_traits>
struct A { virtual ~A() {} };
struct B : A {};
struct D1 { void operator()(A* p) const { delete p; } };
struct D2 { D2& operator=(const D1&) { return *this; } void operator()(A* p) const { delete p; } };
int main() {
  std::cout << std::is_assignable_v<std::unique_ptr<A, D1&>&, std::unique_ptr<B, D1>>
            << std::is_assignable_v<std::unique_ptr<A, D2>&, std::unique_ptr<B, D1>>
            << std::is_constructible_v<std::unique_ptr<A, D2>, std::unique_ptr<B, D1>> << '\n';
}
