extern "C" int printf(const char*, ...);
int f(int x) { return x * 2; }
int f(long) { return 100; }
int g1() {
    int f = 1;
    { int f(int); return f(3); }
}
int g2(int f) {
    int r = f;
    { int f(int); r += f(4); }
    return r;
}
int main() { printf("%d %d\n", g1(), g2(1)); }
