#include <cstdio>
int g = 0;
int bump() { return ++g; }
struct C { int* p; operator int() const { return *p; } };
int main() {
    int a[4] = {10, 20, 30, 40};
    int i = 0;
    a[i++] += i;
    int j = 0;
    a[++j + 1] -= j;
    int k = 1;
    C c{&k};
    a[(k = 3)] += c;
    std::printf("%d %d %d %d %d\n", a[0], a[1], a[2], a[3], i);
}
