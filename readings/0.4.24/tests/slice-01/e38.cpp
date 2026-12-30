struct S { void m() {} };
int main() { void (*p)() = &S::m; return p == nullptr; }
