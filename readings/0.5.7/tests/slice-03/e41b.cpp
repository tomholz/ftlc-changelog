template <class T> struct S { int f(int a = 1 2) { return a; } int g(T t = T() 5) { return 1; } };
int main() { S<int> s; return s.f() + s.g() > 100; }
