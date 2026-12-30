// std::function and std::move_only_function as arguments for a template template parameter.
#include <functional>
#include <cstdio>
template <template <class> class W> struct Holder { W<int(int)> f; };
template <template <class> class W, class Sig> int kind(const W<Sig>&) { return sizeof(Sig*) == sizeof(void*) ? 1 : 0; }
int main() {
    Holder<std::function> h{[](int x) { return x + 1; }};
    Holder<std::move_only_function> m{[](int x) { return x + 2; }};
    std::printf("%d %d\n", h.f(1), m.f(1));
    std::function<int(int)> g = h.f;
    std::printf("%d\n", kind(g));
}
