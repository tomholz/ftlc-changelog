// Pack expansions of functions, addresses and pointers as template arguments.
#include <cstdio>
int one() { return 1; }
int two() { return 2; }
int a = 3, b = 4;
template <int (*... F)()> struct Fs { static int sum() { return (F() + ... + 0); } };
template <int*... P> struct Ps { static int sum() { return (*P + ... + 0); } };
template <const int&... R> struct Rs { static int sum() { return (R + ... + 0); } };
template <auto... V> struct Vs { static constexpr int n = sizeof...(V); };
template <int (*... F)()> int viaF() { return Fs<F...>::sum() + Fs<(&*F)...>::sum(); }
template <int*... P> int viaP() { return Ps<P...>::sum() + Ps<(P + 0)...>::sum() + Rs<*P...>::sum(); }
template <class... T> struct Z { static int z; };
template <class... T> int Z<T...>::z = 5;
template <class... T> int viaT() { return Ps<&Z<T>::z...>::sum(); }
template <class... T> int nulls() { return Ps<static_cast<int*>(sizeof(T) ? nullptr : nullptr)...>::sum == nullptr; }
int main() { std::printf("%d %d %d\n", viaF<one, two>(), viaP<&a, &b>(), viaT<int, char>()); }
