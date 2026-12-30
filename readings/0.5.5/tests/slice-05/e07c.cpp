#include <cstdio>
struct S {
    template <class T> static int z;
    template <class T> static inline int z<T*> = 4;
};
int get() { return S::z<int*> * 10 + S::z<int>; }
template <class T> int S::z = 3;
int main() { printf("%d\n", get()); }
