unsigned long f(unsigned long a, unsigned long b) { unsigned long s = a + b; return s < a ? ~0ul : s; }
