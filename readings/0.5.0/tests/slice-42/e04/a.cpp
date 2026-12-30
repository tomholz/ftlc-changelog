#include <cstdio>
#include <initializer_list>
typedef unsigned char u8;
typedef unsigned short u16;
#define N [[gnu::noinline]]
N int maxu8(const u8* p, long n, int s) { for (long i = 0; i < n; ++i) s = p[i] > s ? p[i] : s; return s; }
N int mins8(const signed char* p, long n, int s) { for (long i = 0; i < n; ++i) s = p[i] < s ? p[i] : s; return s; }
N int maxs16(const short* p, long n, int s) { for (long i = 0; i < n; ++i) s = p[i] > s ? p[i] : s; return s; }
N int minu16(const u16* p, long n, int s) { for (long i = 0; i < n; ++i) s = p[i] < s ? p[i] : s; return s; }
N int and8(const signed char* p, long n, int s) { for (long i = 0; i < n; ++i) s &= p[i]; return s; }
N int or16(const short* p, long n, int s) { for (long i = 0; i < n; ++i) s |= p[i]; return s; }
N int xor8(const u8* p, long n, int s) { for (long i = 0; i < n; ++i) s ^= p[i]; return s; }
int main() {
    static short v[1000];
    unsigned r = 99;
    int bad = 0;
    for (int round = 0; round < 20; ++round) {
        for (short& x : v) r = r * 1103515245u + 12345u, x = short(round % 3 == 0 ? r >> 16 : round % 3 == 1 ? (r >> 20 & 7) : ~(r >> 20 & 7));
        for (long n : {1, 5, 15, 16, 17, 31, 32, 33, 48, 63, 64, 100, 500})
            for (int s : {0, -1, -70000, 70000, 100, -100}) {
                int w[7] = {s, s, s, s, s, s, s};
                for (volatile long i = 0; i < n; i = i + 1) {
                    int b = ((const u8*)v)[i], c = (signed char)b, h = v[i], u = (u16)h;
                    w[0] = b > w[0] ? b : w[0], w[1] = c < w[1] ? c : w[1], w[2] = h > w[2] ? h : w[2], w[3] = u < w[3] ? u : w[3];
                    w[4] &= c, w[5] |= h, w[6] ^= b;
                }
                bad += maxu8((const u8*)v, n, s) != w[0];
                bad += mins8((const signed char*)v, n, s) != w[1];
                bad += maxs16(v, n, s) != w[2];
                bad += minu16((const u16*)v, n, s) != w[3];
                bad += and8((const signed char*)v, n, s) != w[4];
                bad += or16(v, n, s) != w[5];
                bad += xor8((const u8*)v, n, s) != w[6];
            }
    }
    printf("wrong results: %d\n", bad);
}
