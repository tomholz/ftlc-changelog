// A null pointer as template argument of an overloaded function template keeps the parameter's type.
#include <cstdio>
template <int* P> int f(int) { static int n = 0; return ++n; }
template <int* P> int f(const char*) { return 7; }
template <auto V> struct K { static const int v = 0; };
template <int* V> struct K<V> { static const int v = 1; };
template <int* P> int g(int) { return K<P>::v; }
template <int* P> int g(const char*) { return 7; }
int main() {
    f<nullptr>(1);
    int n = f<static_cast<int*>(nullptr)>(1);
    std::printf("%d %d\n", n, g<nullptr>(1));
}
