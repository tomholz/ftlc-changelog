#include <cstdio>
struct A { int a; }; struct B { int b[8]; };
struct Base { int v = 1; }; struct Pad { int p = 9; }; struct Der : Pad, Base {};
Der der;
Der& get() { return der; }
A geta() { return {5}; }
B getb() { return {{1, 2, 3, 4, 5, 6, 7, 8}}; }
int main() {
    Base& (*f)() = reinterpret_cast<Base& (*)()>(&get);
    std::printf("%d\n", (void*)&f() == (void*)&der);
    void (*any)() = reinterpret_cast<void (*)()>(&geta);
    void (*any2)() = reinterpret_cast<void (*)()>(&getb);
    std::printf("%d %d\n", reinterpret_cast<A (*)()>(any)().a, reinterpret_cast<B (*)()>(any2)().b[7]);
}
