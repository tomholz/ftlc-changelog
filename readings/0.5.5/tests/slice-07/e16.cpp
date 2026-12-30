#include <cstdio>
struct G {
    template <class... T> int g() const { return int(sizeof...(T)); }
    template <class... T> static int s() { return int((0 + ... + sizeof(T))); }
};
template <class... T, class A> int h(A a) { return (a.template g<T&...>()) + (a.template g<T*..., int>()) + (A::template s<T&&...>()); }
int main() { std::printf("%d\n", h<char, char>(G{})); }
