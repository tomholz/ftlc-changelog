#include <cstdio>
struct S {
    int v = 0;
    S() {}
    S(const S&) {}
    template <class T> S& operator=(T&&) { v = 5; return *this; }
};
int main() { S s; s = S(); printf("%d\n", s.v); }
