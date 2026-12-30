#include <cstdio>
struct A { int n; A(int n) : n(n) {} };
template <class T> struct S {
    thread_local static T a;
    thread_local constexpr static T b = 2;
    thread_local constinit inline static T c = 3;
    thread_local static inline A d{4};
    thread_local static const A e;
    thread_local static T arr[2];
};
template <class T> thread_local T S<T>::a = 1;
template <class T> thread_local const A S<T>::e{5};
template <class T> thread_local T S<T>::arr[2] = {6, 7};
struct W { thread_local static unsigned long x; thread_local static const char* s; thread_local inline static unsigned y = 9; };
thread_local unsigned long W::x = 8; thread_local const char* W::s = "s";
int main() { using X = S<int>; printf("%d %d %d %d %d %d %lu %s %u\n", X::a, X::b, X::c, X::d.n, X::e.n, X::arr[1], W::x, W::s, W::y); }
