#include <cstdio>
template <class T> extern const T value;
template <class T> int get() { return int(value<T>); }
int early() { return get<int>(); }
template <class T> const T value = T(42);
int main() { std::printf("%d %d\n", early(), int(value<long>)); }
