struct A { virtual void f() {} };
struct B { virtual int g() { return 1; } };
struct C : A, B { void g() {} };
int main() { C c; c.g(); }
