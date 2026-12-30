#include <cstdio>
struct S {
    template <class T> static int z;
    template <class T> static int z<T*>;
};
struct R { template <class T, int N> static const long k; template <class T> static const long k<T, 0>; };
int get() { return S::z<int*> * 10 + S::z<int>; }
long getk() { return R::k<int, 0> * 100 + R::k<int, 7>; }
template <class T> int S::z = 3;
template <class T> int S::z<T*> = 4;
template <class T, int N> const long R::k = N;
template <class T> const long R::k<T, 0> = sizeof(T);
int main() { printf("%d %ld\n", get(), getk()); }
