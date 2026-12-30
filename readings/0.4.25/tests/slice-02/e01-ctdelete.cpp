constexpr int f() { int* p = new int(7); int v = *p; delete[] p; return v; }
static_assert(f() == 7);
int main() {}
