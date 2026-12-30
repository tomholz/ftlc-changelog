#include <cstdio>
struct S { template <class T> static int f(T x) { return int(x) + int(sizeof(T)); } };
int main() {
    S s;
    int (*p)(char) = s.f<char>;
    auto q = s.f<int>;
    std::printf("%d %d\n", p(1), q(1));
}
