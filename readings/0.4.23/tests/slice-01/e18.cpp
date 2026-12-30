#pragma GCC diagnostic ignored "-Wpragmas"
#pragma GCC diagnostic ignored "-Wunknown-warning-option"
#pragma GCC diagnostic ignored "-Wtautological-compare"
#pragma GCC diagnostic ignored "-Wlogical-op"
int f(int a) { return a == a; }
int g(int a) { return a > 1 && a > 1; }
int main() { return f(1) + g(2) - 2; }
