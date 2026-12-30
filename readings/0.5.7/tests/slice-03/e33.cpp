#include <cstdio>
struct S { int c : 5; signed char d; };
int main() {
    int n = 0, m = 0; S s{};
    int arr[3] = {1, 2, 3}, *p = arr;
    (n++, (m++, s.c = 3)) += 4;
    (n++, (m++, s.d = 100)) += 1;
    (n++, (m++, *p++ = 5)) += 6;
    std::printf("%d %d %d %d %d %d %d\n", n, m, s.c, s.d, arr[0], arr[1], int(p - arr));
}
