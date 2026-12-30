#include <cstdio>
namespace n { template <class T> struct W { T v; }; }
struct A {
    template <class T> operator ::n::W<T>() const { return {T(4)}; }
};
int main() { A a; n::W<int> w = a; std::printf("%d\n", w.v); }
