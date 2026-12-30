struct A { virtual void f() {} };
struct B { virtual void g() final {} };
struct C : A, B { void g() {} };
int main() { C c; c.g(); }
