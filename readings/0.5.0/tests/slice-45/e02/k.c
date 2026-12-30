typedef unsigned char u8; typedef unsigned short u16; typedef unsigned u32;
__attribute__((noinline)) void nonzero8(u8* d, const u8* s, long n) {
    for (long i = 0; i < n; ++i, s += 8)
        d[i] = (u8)((s[0] != 0) | (s[1] != 0) << 1 | (s[2] != 0) << 2 | (s[3] != 0) << 3
                  | (s[4] != 0) << 4 | (s[5] != 0) << 5 | (s[6] != 0) << 6 | (s[7] != 0) << 7);
}
__attribute__((noinline)) void above8(u8* d, const u8* s, long n) {
    for (long i = 0; i < n; ++i)
        d[i] = (u8)((s[8*i] > 99) << 7 | (s[8*i+1] > 99) << 6 | (s[8*i+2] > 99) << 5 | (s[8*i+3] > 99) << 4
                  | (s[8*i+4] > 99) << 3 | (s[8*i+5] > 99) << 2 | (s[8*i+6] > 99) << 1 | (s[8*i+7] > 99));
}
__attribute__((noinline)) void below8(u8* d, const signed char* s, long n) {
    for (long i = 0; i < n; ++i)
        d[i] = (u8)((s[8*i] < -3) | (s[8*i+1] < -3) << 1 | (s[8*i+2] < -3) << 2 | (s[8*i+3] < -3) << 3
                  | (s[8*i+4] < -3) << 4 | (s[8*i+5] < -3) << 5 | (s[8*i+6] < -3) << 6 | (s[8*i+7] < -3) << 7);
}
