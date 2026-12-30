struct S { void m(int) {} void m(char) {} };
int main() { void (*p)(int) = &S::m; return p == nullptr; }
