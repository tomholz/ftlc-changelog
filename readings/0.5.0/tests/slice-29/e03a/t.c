/* loops that count set bits one at a time */
int kern(unsigned long x) { int n = 0; while (x) { x &= x - 1; ++n; } return n; }
int low(unsigned x) { int n = 0; while (x) { n += x & 1; x >>= 1; } return n; }
