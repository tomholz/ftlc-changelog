#include <cstdint>
#include <cstdio>
#include <initializer_list>
#include <cstdlib>
typedef unsigned char u8;
typedef long long ll;
#define N [[gnu::noinline]]
N unsigned s8u(const u8* p, long n) { unsigned s = 0; for (long i = 0; i < n; ++i) s += p[i]; return s; }
N ll l8(const u8* p, long n) { ll s = 0; for (long i = 0; i < n; ++i) s += p[i]; return s; }
N int c8(const u8* p, long n, int) { int s = 0; for (long i = 0; i < n; ++i) s += p[i] == 7; return s; }
N int dot16(const short* a, const short* b, long n) { int s = 0; for (long i = 0; i < n; ++i) s += a[i] * b[i]; return s; }
N ll ldot16(const short* a, const short* b, long n) { ll s = 0; for (long i = 0; i < n; ++i) s += a[i] * b[i]; return s; }
N ll lsub16(const short* a, const short* b, long n) { ll s = 5; for (long i = 0; i < n; ++i) s -= a[i] * b[i]; return s; }
N ll sq16(const short* a, long n) { ll s = 0; for (long i = 0; i < n; ++i) s += a[i] * a[i]; return s; }
N ll ldot8(const u8* a, const u8* b, long n) { ll s = 0; for (long i = 0; i < n; ++i) s += a[i] * b[i]; return s; }
N int sums8(const signed char* a, long n) { int s = 0; for (long i = 0; i < n; ++i) s += a[i]; return s; }
N int diff2(const u8* a, const u8* b, long n) { int s = 0; for (long i = 0; i < n; ++i) { int d = a[i] - b[i]; s += d * d; } return s; }
static short A[600000], B[600000];
static u8 C[600000], D[600000];
int main() {
    int bad = 0;
    for (int fill = 0; fill < 3; ++fill) {
        unsigned r = 12345;
        for (int i = 0; i < 600000; ++i) {
            r = r * 1103515245u + 12345u;
            A[i] = fill == 0 ? short(r >> 16) : fill == 1 ? -32768 : 32767, B[i] = fill == 0 ? short(r >> 8) : -32768;
            C[i] = fill == 0 ? u8(r >> 16) & 15 : 255, D[i] = fill == 0 ? u8(r >> 24) : fill == 1 ? 255 : 0;
        }
        for (long n : {0, 1, 7, 15, 16, 17, 31, 32, 33, 47, 63, 64, 65, 100, 1000, 600000}) {
            ll w[10] = {}; w[5] = 5;
            for (volatile long i = 0; i < n; i = i + 1) {
                ll a = A[i], b = B[i], c = C[i], d = D[i];
                w[0] += c, w[1] += c, w[2] += c == 7, w[3] += a * b, w[4] += a * b, w[5] -= a * b, w[6] += a * a;
                w[7] += c * d, w[8] += (signed char)C[i], w[9] += (c - d) * (c - d);
            }
            bool big = n > 1;  // the int product sum would overflow with extreme values
            bad += s8u(C, n) != unsigned(w[0]);
            bad += l8(C, n) != w[1];
            bad += c8(C, n, 0) != w[2];
            if (!(big && (fill || w[3] != int(w[3]) || n > 1000))) bad += dot16(A, B, n) != w[3];
            bad += ldot16(A, B, n) != w[4];
            bad += lsub16(A, B, n) != w[5];
            bad += sq16(A, n) != w[6];
            bad += ldot8(C, D, n) != w[7];
            bad += sums8((const signed char*)C, n) != w[8];
            if (n <= 1000) bad += diff2(C, D, n) != w[9];
        }
    }
    printf("wrong results: %d\n", bad);
}
