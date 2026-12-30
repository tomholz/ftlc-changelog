#include <cstdio>
double f(const double& d) { return d; }
float g(float&& d) { return d; }
int h(const int& d) { return d; }
int main() {
    __int128 i = -7; unsigned __int128 u = 9;
    const double& r = i;
    printf("%g %g %g %d %d\n", f(i), g(u), r, h(i), h(u));
}
