struct S { int v; constexpr S(int x) : v(x) {} constexpr const int* p() const { return &v; } };
constexpr int f() { const int* q = S(5).p(); return *q; }
constexpr int r = f();
int main() { return r - 5; }
