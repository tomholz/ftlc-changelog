constexpr int f(int x) { if (x > 0) return 1; }
static_assert(f(0) == 0);
int main() { return 0; }
