struct S { int a : 3 __attribute__((aligned(8))); __attribute__((aligned(8))) int b : 3; };
int main() { return sizeof(S) == 16 ? 0 : 1; }
