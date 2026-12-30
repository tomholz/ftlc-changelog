struct S { static int f(int) { return 1; } static int f(char) { return 2; } };
int main() { int (*p)(long) = &S::f; return p == nullptr; }
