int f(void) { int y; __asm__("" : "=r"(y) : "0"(5)); return y * 3; }
