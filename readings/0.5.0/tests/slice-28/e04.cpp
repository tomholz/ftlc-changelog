#include <cstdio>
#include <utility>
struct Base {
    template <class T> int run(T) { return 1; }
};
struct Derived : Base {
    int run(int) = delete;
};
template <class D> concept can_run = requires(D d) { d.run(1L); };
template <class D> concept can_run_int = requires(D d) { d.run(1); };
int main() { std::printf("%d %d\n", can_run<Derived>, can_run_int<Derived>); }
