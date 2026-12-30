#include <cstdio>
#include <initializer_list>
struct B { int k; B(int a, int b) : k(a * b) {} B(std::initializer_list<int> l) : k(100 + (int)l.size()) {} };
struct D : B { using B::B; };
struct T { int k; T(int, int) : k(1) {} template <class U> T(std::initializer_list<U> l) : k(200 + (int)l.size()) {} };
int main() { D* d = new D{2, 3}; T* t = new T{4, 5}; printf("%d %d\n", d->k, t->k); }
