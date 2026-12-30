#include <cstdio>
template <class T> struct Elem;
template <class T> struct Elem<T*> { using type = T; };
template <class A, class B> struct Wrap { using type = A; };
template <class T> int f(T t) {
    using X = typename Wrap<Elem<decltype(t.p)>, int>::type::type;
    using Y = typename Wrap<Wrap<Elem<decltype(t.p)>, int>, char>::type::type::type;
    return sizeof(X) * 100 + sizeof(Y);
}
struct P { short* p; };
int main() { std::printf("%d\n", f(P{})); }
