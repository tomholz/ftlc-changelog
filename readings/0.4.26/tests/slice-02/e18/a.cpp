struct S { void f() & {} void f() && = delete; };
int main() { S().f(); }
