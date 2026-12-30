#include <cstdio>
#include <type_traits>
template <class T> struct H {
    void (*f(void (*cb)() noexcept) noexcept(sizeof(T) == 4))(int) { return nullptr; }
    auto g(int) noexcept(noexcept(T())) -> void (*)(int) noexcept(false) { return nullptr; }
    int y = 1;
};
int main() { H<int> h; H<char> k; std::printf("%d %d %d %d\n", noexcept(h.f(nullptr)), noexcept(k.f(nullptr)), noexcept(h.g(1)), k.y); }
