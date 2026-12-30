// Allocates and frees 32 MiB 140 times (4.4 GiB in all, 32 MiB at a time) in a constant expression.
constexpr int f() {
    int r = 0;
    for (int i = 0; i < 140; ++i) { char* p = new char[32 << 20]; p[0] = 1; r += p[0]; delete[] p; }
    return r;
}
static_assert(f() == 140);
int main() {}
