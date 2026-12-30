// A static reference to a class that the initializer converts to.
#include <cstdio>
struct A { long pad = 7; operator struct B() const; };
struct B { int v; };
A::operator B() const { return {42}; }
struct C { int v; C(const A& a) : v(int(a.pad)) {} };
A a;
const B& at_namespace = a;
const C& through_ctor = a;
int main() {
    static const B& local = a;
    static const C& local_ctor = a;
    std::printf("%d %d %d %d\n", at_namespace.v, through_ctor.v, local.v, local_ctor.v);
}
