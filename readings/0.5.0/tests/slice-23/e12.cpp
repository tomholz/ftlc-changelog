// 1.2 million calls that each leave behind the address of a local array, in a constant expression.
constexpr int g(const int*& out, int i) { int t[2] = {i, 1}; out = t; return t[1]; }
constexpr int f() {
    int s = 0;
    const int* p = nullptr;
    for (int i = 0; i < 1200; ++i)
        for (int j = 0; j < 1000; ++j) s += g(p, j);
    return s;
}
constexpr int v = f();
static_assert(v == 1200000);
int main() {}
