#include <string>
#include <cstdio>
using S = std::string;
template <class T> std::size_t g() { return (T::npos) + 1; }
int main() {
    std::printf("%d\n", int((S::npos) == S::npos));
    std::printf("%d %d\n", int(sizeof(S::npos)), int(sizeof(std::string::npos)));
    std::printf("%d\n", int(noexcept(S::npos)));
    bool x(S::npos > 3);
    std::printf("%d %d\n", x, int(g<S>()));
    static_assert(__is_same(decltype(S::npos), const std::size_t));
    (void)S::npos;
    S::npos == 3;
}
