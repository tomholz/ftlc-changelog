#include <cstdio>
struct S { unsigned a : 4, b : 4; };
int n = 0;
int main() {
    S s{1, 2}, t{3, 4};
    (n++, s).a += 2;
    (n > 0 ? s : t).b++;
    (s = t).a += 5;
    (n++, n++, t).b |= 8;
    ++(n < 0 ? s : t).a;
    std::printf("%d %d %d %d %d\n", s.a, s.b, t.a, t.b, n);
}
