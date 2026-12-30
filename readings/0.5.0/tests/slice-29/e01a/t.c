/* loops that shift a value to the right until nothing (or little) is left */
int bits(unsigned x) { int n = 0; do { x >>= 1; ++n; } while (x); return n; }
int digits16(unsigned long x) { int n = 0; do { x >>= 4; ++n; } while (x); return n; }
int bytes7(unsigned long x) { int n = 1; while (x >= 128) { x >>= 7; ++n; } return n; }
