#include <cstdio>
template <class T> struct A { static constexpr int value = sizeof(T); };
template <class... T> struct R {
    template <class... U> static int sum(U... value) { return (0 + ... + A<T>::value) + (0 + ... + value); }
    template <class... U> static int zip(U... value) { int r[] = {A<T>::value...}; return r[0] + sizeof...(value); }
};
int main() { std::printf("%d %d\n", R<int, char, char>::sum(10, 20), R<int, char>::zip(1)); }
