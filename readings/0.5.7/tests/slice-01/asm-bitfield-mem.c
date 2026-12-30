struct S { int b : 3; };
int main(void) { struct S s = {1}; __asm__ volatile("" : : "m"(s.b)); return 0; }
