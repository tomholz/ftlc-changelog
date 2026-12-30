struct S { alignas(8) int a : 3; int b; };
int main() { return sizeof(S) == 0; }
