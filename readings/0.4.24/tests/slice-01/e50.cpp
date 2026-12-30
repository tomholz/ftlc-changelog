#include <cstdio>
template <class T> struct Al {};
template <class T, class A = Al<T>> struct Vec {};
template <class T, class U> struct P { static constexpr int n = 0; };
template <class T, class U, class A> struct P<Vec<T, A>, U> { static constexpr int n = 1; };
template <class T, class U> struct P<Vec<T>, Vec<U>> { static constexpr int n = 2; };
template <class T, int N = 3> struct Ar {};
template <class T> struct Q { static constexpr int n = 0; };
template <class T, int N> struct Q<Ar<T, N>> { static constexpr int n = 1; };
template <class T> struct Q<Ar<T *>> { static constexpr int n = 2; };
int main() { std::printf("%d %d %d\n", P<Vec<int>, Vec<char>>::n, Q<Ar<int *>>::n, Q<Ar<int>>::n); }
