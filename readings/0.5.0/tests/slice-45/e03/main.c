#include <stdio.h>
#include <string.h>
void cmul(double*, const double*, const double*, long); void cmulf(float*, const float*, const float*, long);
void scale4(float*, const float*, float, float, long); void butterfly(double*, const double*, long);
static double a[300], b[300], d[300]; static float fa[300], fb[300], fd[300]; static unsigned h = 1;
static void mix(void) {
    const unsigned char *p = (const unsigned char*)d, *q = (const unsigned char*)fd;
    for (unsigned i = 0; i < sizeof d; ++i) h = h * 31 + p[i];
    for (unsigned i = 0; i < sizeof fd; ++i) h = h * 31 + q[i];
    memset(d, 0, sizeof d); memset(fd, 0, sizeof fd);
}
int main() {
    for (int i = 0; i < 300; ++i) { a[i] = i / 7.0; b[i] = 3 - i / 11.0; fa[i] = (float)a[i]; fb[i] = (float)b[i]; }
    for (long n = 0; n < 70; ++n) {
        cmul(d, a, b, n); cmulf(fd, fa, fb, n); mix(); scale4(fd, fa, 0.3f, 1.7f, n); butterfly(d, a, n); mix();
    }
    printf("%08x\n", h);
}
