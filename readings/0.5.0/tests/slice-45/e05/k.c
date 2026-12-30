typedef unsigned char u8; typedef unsigned u32;
void swap_rb(u8* d, const u8* s, long n) {
    for (long i = 0; i < n; ++i) { d[4*i] = s[4*i+2]; d[4*i+1] = s[4*i+1]; d[4*i+2] = s[4*i]; d[4*i+3] = s[4*i+3]; }
}
void rgb_to_rgba(u8* d, const u8* s, long n) {
    for (long i = 0; i < n; ++i) { d[4*i] = s[3*i]; d[4*i+1] = s[3*i+1]; d[4*i+2] = s[3*i+2]; d[4*i+3] = 255; }
}
void rgba_to_rgb(u8* d, const u8* s, long n) {
    for (long i = 0; i < n; ++i) { d[3*i] = s[4*i]; d[3*i+1] = s[4*i+1]; d[3*i+2] = s[4*i+2]; }
}
void byteswap(u32* d, const u32* s, long n) {
    for (long i = 0; i < n; ++i) d[i] = s[i] >> 24 | (s[i] >> 8 & 0xff00) | (s[i] << 8 & 0xff0000) | s[i] << 24;
}
void planes(u8* d, const u8* a, const u8* b, const u8* c, long n) {
    for (long i = 0; i < n; ++i) { d[3*i] = a[i]; d[3*i+1] = b[i]; d[3*i+2] = c[i]; }
}
void split(short* a, short* b, const short* s, long n) {
    for (long i = 0; i < n; ++i) { a[i] = s[2*i]; b[i] = s[2*i+1]; }
}
void mirror(u8* d, const u8* s, long n) {
    for (long i = 0; i < n; ++i) { d[2*i] = s[2*(n-1-i)]; d[2*i+1] = s[2*(n-1-i)+1]; }
}
void nonzero8(u8* d, const u8* s, long n) {
    for (long i = 0; i < n; ++i, s += 8)
        d[i] = (u8)((s[0] != 0) | (s[1] != 0) << 1 | (s[2] != 0) << 2 | (s[3] != 0) << 3
                  | (s[4] != 0) << 4 | (s[5] != 0) << 5 | (s[6] != 0) << 6 | (s[7] != 0) << 7);
}
void above8(u8* d, const u8* s, long n) {
    for (long i = 0; i < n; ++i)
        d[i] = (u8)((s[8*i] > 99) << 7 | (s[8*i+1] > 99) << 6 | (s[8*i+2] > 99) << 5 | (s[8*i+3] > 99) << 4
                  | (s[8*i+4] > 99) << 3 | (s[8*i+5] > 99) << 2 | (s[8*i+6] > 99) << 1 | (s[8*i+7] > 99));
}
void below8(u8* d, const signed char* s, long n) {
    for (long i = 0; i < n; ++i)
        d[i] = (u8)((s[8*i] < -3) | (s[8*i+1] < -3) << 1 | (s[8*i+2] < -3) << 2 | (s[8*i+3] < -3) << 3
                  | (s[8*i+4] < -3) << 4 | (s[8*i+5] < -3) << 5 | (s[8*i+6] < -3) << 6 | (s[8*i+7] < -3) << 7);
}
void cmul(double* d, const double* a, const double* b, long n) {
    for (long i = 0; i < n; ++i) {
        double x = a[2*i], y = a[2*i+1], u = b[2*i], v = b[2*i+1];
        d[2*i] = x * u - y * v; d[2*i+1] = x * v + y * u;
    }
}
void cmulf(float* d, const float* a, const float* b, long n) {
    for (long i = 0; i < n; ++i) {
        float x = a[2*i], y = a[2*i+1], u = b[2*i], v = b[2*i+1];
        d[2*i] = x * u - y * v; d[2*i+1] = x * v + y * u;
    }
}
void scale4(float* d, const float* a, float p, float q, long n) {
    for (long i = 0; i < n; ++i) {
        d[4*i] = a[4*i] * p + q; d[4*i+1] = a[4*i+1] * p + q; d[4*i+2] = a[4*i+2] * p + q; d[4*i+3] = a[4*i+3] * q + p;
    }
}
void butterfly(double* d, const double* a, long n) {
    for (long i = 0; i < n; ++i) { d[2*i] = a[2*i] + a[2*i+1]; d[2*i+1] = a[2*i] - a[2*i+1]; }
}
void expand01(u8* d, const u8* bits, int n) { for (int i = 0; i < n; ++i) d[i] = bits[i >> 3] >> (i & 7) & 1; }
void expandff(u8* d, const u8* bits, int n) { for (int i = 0; i < n; ++i) d[i] = bits[i >> 3] & (1 << (i & 7)) ? 255 : 0; }
void expandmsb(u8* d, const u8* bits, int n) { for (int i = 0; i < n; ++i) d[i] = bits[i >> 3] >> (7 - (i & 7)) & 1 ? 'x' : '.'; }
void* volatile keep[] = { (void*)swap_rb, (void*)rgb_to_rgba, (void*)rgba_to_rgb, (void*)byteswap, (void*)planes, (void*)split,
    (void*)mirror, (void*)nonzero8, (void*)above8, (void*)below8, (void*)cmul, (void*)cmulf, (void*)scale4, (void*)butterfly,
    (void*)expand01, (void*)expandff, (void*)expandmsb };
int main(void) { return keep[1] == 0; }
