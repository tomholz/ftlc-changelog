#include <cstdio>
template <class T> struct S {
    int get(T) { return 1; }
    template <class U> int get(U) { return 2; }
};
template <> template <> int S<int>::get(char) { return 3; }
int main() { S<int> a; std::printf("%d %d %d\n", a.get(1), a.get('c'), a.get(2L)); }
