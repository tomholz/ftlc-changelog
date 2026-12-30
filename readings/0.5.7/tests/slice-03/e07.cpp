#include <cstdio>
template <class A> struct S {
    template <class T> static constexpr int v = 1;
    template <class T> static constexpr int v<T*> = 2;
    template <class T, class U> static const int w;
    template <class T> static int m;
};
template <class A> template <class T, class U> const int S<A>::w = 3;
template <class A> template <class T> const int S<A>::w<T, int> = 4;
template <class A> template <class T> int S<A>::m = 5;
template <class A> template <class T> int S<A>::m<T&> = 6;
constexpr int c = S<char>::v<int*>;
int main() {
    std::printf("%d %d %d", S<int>::v<int>, S<int>::v<int*>, c);
    std::printf(" %d %d %d %d\n", S<int>::w<int, char>, S<int>::w<char, int>, S<int>::m<int>, S<int>::m<int&>);
}
