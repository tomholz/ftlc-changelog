struct S { alignas(8) int b : 3; };
int main() { return sizeof(S) == 0; }
