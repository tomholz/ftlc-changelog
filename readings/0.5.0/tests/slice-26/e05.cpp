#include <cstdio>
template <class... T> int f(T... t) {
    return [x(t...)] { return x + 1; }();
}
template <class... T> int g(T... t) {
    return [x{(t * 2)...}] { return x + 1; }();
}
int main() { std::printf("%d %d\n", f(5), g(6)); }
