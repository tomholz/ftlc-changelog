struct S { unsigned b : 3; };
int main(void) { struct S s = {0}; int one = 1; int r = (s.b ?: -1) < 0, q = (one ? -1 : s.b) < 0; return r && q ? 0 : 1; }
