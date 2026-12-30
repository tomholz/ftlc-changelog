int f(int); int f(double);
int main() { return sizeof(&f) == 8 ? 0 : sizeof(f); }
