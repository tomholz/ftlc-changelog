struct A { virtual void f() {} };
struct B { virtual void g() noexcept {} };
struct C : A, B { void g() {} };
int main() { C c; c.g(); }
