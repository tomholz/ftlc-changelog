#include <cstdio>
int hit = 0;
int f(int x) { hit += x; return x; }
int main() {
    int a = 4;
    int(f(3));
    int((f(a)));
    int((a)) , hit++;
    (void)a;
    std::printf("%d\n", hit);
}
