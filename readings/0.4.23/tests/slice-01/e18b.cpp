#pragma GCC diagnostic ignored "-Wpragmas"
#pragma GCC diagnostic ignored "-Wunknown-warning-option"
#pragma GCC diagnostic ignored "-Wreorder-ctor"
#pragma GCC diagnostic ignored "-Wdelete-non-abstract-non-virtual-dtor"
struct A { int x, y; A() : y(1), x(2) {} };
struct B { virtual int f() { return 0; } };
int main() { A a; B* b = new B; int r = b->f(); delete b; return r + a.x + a.y - 3; }
