#include <cstdio>
int hit = 0;
int f(int x) { hit += x; return x; }
int main() {
    int a = 4;
    int(f(a));
    int(f(1) + 2);
    std::printf("%d\n", hit);
}
