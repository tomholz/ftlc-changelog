typedef int foo;
struct S { int (foo)(int a) { return a + 1; } };
int main() { S s; return s.foo(1) == 2 ? 0 : 1; }
