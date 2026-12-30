constexpr int f() { int* p = new int[1]{7}; int v = p[0]; delete p; return v; }
static_assert(f() == 7);
int main() {}
