#include <cstdio>
struct A { int n; A(int n) : n(n) {} int f() { return 1; } int f() const { return 2; } };
int pick(A&) { return 1; }
int pick(const A&) { return 2; }
int runtime = 4;
template <class T> const A a{runtime + int(sizeof(T))};
template <class T> const A u(runtime);
struct S { template <class T> static const A m; template <class T> static inline const A n{runtime}; };
template <class T> const A S::m{runtime};
int main() {
    printf("%d%d %d%d %d%d %d%d\n", a<int>.f(), pick(a<int>), u<int>.f(), pick(u<int>), S::m<int>.f(), pick(S::m<int>), S::n<int>.f(), pick(S::n<int>));
}
