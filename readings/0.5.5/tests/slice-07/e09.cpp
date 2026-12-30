#include <cstdio>
#include <type_traits>
struct A { A(); A(A&&) noexcept(false); A(const A&&) noexcept; };
struct B { B(); B(const B&&) noexcept(false); B(B&&) noexcept; };
struct C { C(); C(C&&) noexcept; C(const C&&) noexcept(false); };
int main() {
    std::printf("%d %d %d\n", int(std::is_nothrow_move_constructible_v<A>), int(std::is_nothrow_move_constructible_v<B>),
                int(std::is_nothrow_move_constructible_v<C>));
}
