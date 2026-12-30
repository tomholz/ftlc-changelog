struct S { S() = delete("needs a name"); S(int); S& operator=(const S&) = delete("not assignable"); };
int main() { S a(1), b(2); a = b; }
