#include <cstdio>
#include <type_traits>
struct S {
    S() = default;
    S(const S&) {}
    template <class T> S(T&&) noexcept {}
};
struct R {
    R() = default;
    R(const R&) noexcept {}
    template <class T> R(T&&) {}
};
int main() {
    std::printf("%d %d\n", int(std::is_nothrow_move_constructible_v<S>), int(std::is_nothrow_move_constructible_v<R>));
}
