struct S { int b : 5; } s = {3};
int n;
struct S *at(void) { ++n; return &s; }
int main(void) { __asm__("" : "=r"(at()->b) : "0"(6)); return n == 1 && s.b == 6 ? 0 : 1; }
