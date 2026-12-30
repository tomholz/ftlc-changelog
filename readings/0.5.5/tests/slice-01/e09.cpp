#include <cstdio>
#include <functional>
template <class T> struct Arg;
template <template <class> class W, class S> struct Arg<W<S>> { static constexpr int n = 1; };
template <template <class> class W> int call() { W<int(int)> f = [](int x) { return x + 1; }; return f(1); }
int main() { std::printf("%d %d\n", Arg<std::function<int(int)>>::n, call<std::function>()); }
