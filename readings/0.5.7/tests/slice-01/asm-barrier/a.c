int f(void) { int x = 5; __asm__("" : "+r"(x)); return x * 3; }
