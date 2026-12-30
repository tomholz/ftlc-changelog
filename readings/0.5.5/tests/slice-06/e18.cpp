// Lambdas with auto parameters inside a function with auto parameters.
#include <cstdio>
int outer(auto a, auto b) {
    auto l = []<class T>(T t, auto c, auto d) { return (int)(sizeof(t) * 100 + sizeof(c) * 10 + sizeof(d)); };
    auto k = [&]<class T>(T, auto c) { return [&]<class U>(U, auto d) { return (int)(sizeof(a) * 1000 + sizeof(b) * 100 + sizeof(c) * 10 + sizeof(d)); }(1, short(1)); };
    return l(1, 'x', short(1)) + k(1, 'c');
}
int main() { std::printf("%d\n", outer(1, 2.0)); }
