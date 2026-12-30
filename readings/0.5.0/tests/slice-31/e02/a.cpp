// mix is called from several functions; in walk the call is in a one-block loop that an outer loop may skip
unsigned mix(unsigned a, unsigned b, const unsigned *t) {
    a ^= t[0] + b; a *= 31; a += b >> 3; a ^= a << 7; a += t[1]; a ^= a >> 9; a *= 17; a -= b << 2;
    a ^= t[2]; a += a << 5; a ^= a >> 11; a *= 13; a += b >> 5; a ^= a << 3; a -= t[3]; a ^= a >> 2;
    a ^= t[4] + b; a *= 37; a += b >> 7; a ^= a << 6; a += t[5]; a ^= a >> 8; a *= 19; a -= b << 4;
    a ^= t[6] + b; a *= 41; a += b >> 9; a ^= a << 4; a += t[7]; a ^= a >> 6; a *= 23; a -= b << 6;
    return a;
}
unsigned one(unsigned x, const unsigned *t) { return mix(x, 1, t) + 1; }
unsigned two(unsigned x, const unsigned *t) { return mix(x, x, t) + 2; }
unsigned three(unsigned x, const unsigned *t) { return mix(x, 3, t) + 3; }
unsigned walk(const unsigned *first, const int *kind, int n, unsigned s, const unsigned *t) {
    for (int i = 0; i < n; ++i) {
        if (kind[i] > 7) {
            unsigned j = first[i];
            do { s = mix(s, j, t); } while (++j < 1000);
        }
    }
    return s;
}
