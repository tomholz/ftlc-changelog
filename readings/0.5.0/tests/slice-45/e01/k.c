typedef unsigned char u8; typedef unsigned u32;
__attribute__((noinline)) void swap_rb(u8* d, const u8* s, long n) {
    for (long i = 0; i < n; ++i) { d[4*i] = s[4*i+2]; d[4*i+1] = s[4*i+1]; d[4*i+2] = s[4*i]; d[4*i+3] = s[4*i+3]; }
}
__attribute__((noinline)) void rgb_to_rgba(u8* d, const u8* s, long n) {
    for (long i = 0; i < n; ++i) { d[4*i] = s[3*i]; d[4*i+1] = s[3*i+1]; d[4*i+2] = s[3*i+2]; d[4*i+3] = 255; }
}
__attribute__((noinline)) void rgba_to_rgb(u8* d, const u8* s, long n) {
    for (long i = 0; i < n; ++i) { d[3*i] = s[4*i]; d[3*i+1] = s[4*i+1]; d[3*i+2] = s[4*i+2]; }
}
__attribute__((noinline)) void byteswap(u32* d, const u32* s, long n) {
    for (long i = 0; i < n; ++i) d[i] = s[i] >> 24 | (s[i] >> 8 & 0xff00) | (s[i] << 8 & 0xff0000) | s[i] << 24;
}
__attribute__((noinline)) void planes(u8* d, const u8* a, const u8* b, const u8* c, long n) {
    for (long i = 0; i < n; ++i) { d[3*i] = a[i]; d[3*i+1] = b[i]; d[3*i+2] = c[i]; }
}
__attribute__((noinline)) void split(short* a, short* b, const short* s, long n) {
    for (long i = 0; i < n; ++i) { a[i] = s[2*i]; b[i] = s[2*i+1]; }
}
__attribute__((noinline)) void mirror(u8* d, const u8* s, long n) {
    for (long i = 0; i < n; ++i) { d[2*i] = s[2*(n-1-i)]; d[2*i+1] = s[2*(n-1-i)+1]; }
}
