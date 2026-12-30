#include <cstdio>
struct Base { virtual int f() const { return 1; } virtual ~Base() = default; };
struct Derived : Base { int f() const override { return 2; } };
const char* const names[] = {"zero", "one", "two"};
int main() { Derived d; const Base& b = d; std::puts(names[b.f()]); }
