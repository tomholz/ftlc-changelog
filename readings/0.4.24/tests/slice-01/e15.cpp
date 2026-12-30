#include <cstdio>
template <class T> struct Inner { int v = 3; };
template <class T> struct Outer { T t; };
int main() {
    Outer<struct Inner<int>> o;
    std::printf("%d\n", o.t.v);
}
